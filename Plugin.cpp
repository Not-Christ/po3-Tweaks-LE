#include <Windows.h>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cstdarg>
#include <mutex>
#include <string>
#include <unordered_map>

#include "ITypes.h"
#include "skse/PluginAPI.h"

namespace
{
	constexpr std::uint32_t kRuntimeLE = 0x09200000;
	constexpr std::uintptr_t kPreferredBase = 0x00400000;
	constexpr std::size_t kGetEditorIDSlot = 0x32;
	constexpr std::size_t kSetEditorIDSlot = 0x33;
	using SetEditorID = bool(__thiscall*)(void*, const char*);
	using GetEditorID = const char*(__thiscall*)(void*);
	using LookupByEditorID = void*(__cdecl*)(const char* const*);
	using LookupFormByID = void*(__cdecl*)(std::uint32_t);
	constexpr std::uintptr_t kLookupByEditorID = 0x00451B10;
	constexpr std::uintptr_t kLookupFormByID = 0x00451A30;
	constexpr std::uint32_t kIronSwordFormID = 0x00012EB7;
	constexpr std::uint32_t kActorTypeNPCFormID = 0x00013794;
	constexpr std::uint32_t kVendorWeaponFormID = 0x0008F958;
	constexpr char kIronSwordEditorID[] = "IronSword";
	constexpr char kActorTypeNPCEditorID[] = "ActorTypeNPC";
	constexpr char kVendorWeaponEditorID[] = "VendorItemWeapon";
	std::mutex g_lock;
	std::unordered_map<std::uint32_t, std::string> g_byID;
	std::unordered_map<std::string, std::uint32_t> g_byName;
	std::unordered_map<std::uintptr_t, SetEditorID> g_setOriginals;
	std::unordered_map<std::uintptr_t, GetEditorID> g_getOriginals;
	std::unordered_map<std::uintptr_t, std::uint32_t> g_formIDs;
	LookupByEditorID g_lookupOriginal{};
	std::uint8_t* g_lookupTrampoline{};
	HANDLE g_logFile{ INVALID_HANDLE_VALUE };

	std::string folded(const char* text)
	{
		std::string result = text ? text : "";
		for (auto& ch : result) if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch + ('a' - 'A'));
		return result;
	}

	std::uint32_t form_id(void* form)
	{
		return *reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(form) + 0x0C);
	}

	bool __fastcall set_editor_id(void* form, void*, const char* name)
	{
		auto* vtable = *reinterpret_cast<void***>(form);
		const auto slotIndex = kSetEditorIDSlot;
		auto slot = reinterpret_cast<std::uintptr_t>(&vtable[slotIndex]);
		SetEditorID original{};
		{
			std::lock_guard<std::mutex> guard(g_lock);
			auto it = g_setOriginals.find(slot);
			if (it != g_setOriginals.end()) original = it->second;
		}
		if (!original) return false;
		const bool result = original(form, name);
		if (result && name && *name) {
			const auto id = form_id(form);
			if ((id >> 24) == 0xFF) return result;
			std::lock_guard<std::mutex> guard(g_lock);
			auto old = g_byID.find(id);
			if (old != g_byID.end()) g_byName.erase(folded(old->second.c_str()));
			g_byID[id] = name;
			g_byName[folded(name)] = id;
			g_formIDs[reinterpret_cast<std::uintptr_t>(form)] = id;
		}
		return result;
	}

	const char* __fastcall get_cached_editor_id(void* form, void*)
	{
		GetEditorID original{};
		{
			std::lock_guard<std::mutex> guard(g_lock);
			auto known = g_formIDs.find(reinterpret_cast<std::uintptr_t>(form));
			const auto id = known == g_formIDs.end() ? form_id(form) : known->second;
			auto it = g_byID.find(id);
			if (it != g_byID.end() && !it->second.empty()) return it->second.c_str();
			auto slot = reinterpret_cast<std::uintptr_t>(&reinterpret_cast<void**>(*reinterpret_cast<void***>(form))[kGetEditorIDSlot]);
			auto getter = g_getOriginals.find(slot);
			if (getter != g_getOriginals.end()) original = getter->second;
		}
		return original ? original(form) : "";
	}

	void* __cdecl lookup_by_editor_id_hook(const char* const* edidRef)
	{
		if (g_lookupOriginal) {
			if (auto* form = g_lookupOriginal(edidRef)) return form;
		}
		if (!edidRef || !*edidRef || !**edidRef) return nullptr;
		std::uint32_t id{};
		{
			std::lock_guard<std::mutex> guard(g_lock);
			auto it = g_byName.find(folded(*edidRef));
			if (it == g_byName.end()) return nullptr;
			id = it->second;
		}
		auto base = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
		return reinterpret_cast<LookupFormByID>(base + kLookupFormByID - kPreferredBase)(id);
	}

	bool install_lookup_detour(std::uintptr_t base)
	{
		auto* target = reinterpret_cast<std::uint8_t*>(base + kLookupByEditorID - kPreferredBase);
		// IDA: 51 56 | 8B 74 24 0C; complete six-byte instructions, no relative operand.
		constexpr std::size_t stolen = 6;
		const std::uint8_t expected[stolen] = { 0x51, 0x56, 0x8B, 0x74, 0x24, 0x0C };
		if (std::memcmp(target, expected, stolen) != 0) return false;
		DWORD oldProtection{};
		if (!VirtualProtect(target, stolen, PAGE_EXECUTE_READWRITE, &oldProtection)) return false;
		g_lookupTrampoline = static_cast<std::uint8_t*>(VirtualAlloc(nullptr, stolen + 5, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
		if (!g_lookupTrampoline) { DWORD ignored{}; VirtualProtect(target, stolen, oldProtection, &ignored); return false; }
		std::memcpy(g_lookupTrampoline, target, stolen);
		g_lookupTrampoline[stolen] = 0xE9;
		*reinterpret_cast<std::int32_t*>(g_lookupTrampoline + stolen + 1) = static_cast<std::int32_t>((target + stolen) - (g_lookupTrampoline + stolen + 5));
		g_lookupOriginal = reinterpret_cast<LookupByEditorID>(g_lookupTrampoline);
		target[0] = 0xE9;
		*reinterpret_cast<std::int32_t*>(target + 1) = static_cast<std::int32_t>(reinterpret_cast<std::uint8_t*>(&lookup_by_editor_id_hook) - (target + 5));
		target[5] = 0x90;
		FlushInstructionCache(GetCurrentProcess(), target, stolen);
		DWORD ignored{};
		return VirtualProtect(target, stolen, oldProtection, &ignored) != FALSE;
	}

	bool install_setter(void* table)
	{
		auto* entries = reinterpret_cast<void**>(table);
		auto address = reinterpret_cast<std::uintptr_t>(&entries[kSetEditorIDSlot]);
		std::lock_guard<std::mutex> guard(g_lock);
		if (g_setOriginals.count(address)) return true;
		DWORD protection{};
		if (!VirtualProtect(&entries[kSetEditorIDSlot], sizeof(void*), PAGE_EXECUTE_READWRITE, &protection)) return false;
		g_setOriginals.emplace(address, reinterpret_cast<SetEditorID>(entries[kSetEditorIDSlot]));
		entries[kSetEditorIDSlot] = reinterpret_cast<void*>(&set_editor_id);
		FlushInstructionCache(GetCurrentProcess(), &entries[kSetEditorIDSlot], sizeof(void*));
		DWORD ignored{};
		return VirtualProtect(&entries[kSetEditorIDSlot], sizeof(void*), protection, &ignored) != FALSE;
	}

	bool install_getter(void* table)
	{
		auto* entries = reinterpret_cast<void**>(table);
		if (entries[kGetEditorIDSlot] != reinterpret_cast<void*>(0x00401AA0)) return true;
		auto address = reinterpret_cast<std::uintptr_t>(&entries[kGetEditorIDSlot]);
		std::lock_guard<std::mutex> guard(g_lock);
		if (g_getOriginals.count(address)) return true;
		DWORD protection{};
		if (!VirtualProtect(&entries[kGetEditorIDSlot], sizeof(void*), PAGE_EXECUTE_READWRITE, &protection)) return false;
		g_getOriginals.emplace(address, reinterpret_cast<GetEditorID>(entries[kGetEditorIDSlot]));
		entries[kGetEditorIDSlot] = reinterpret_cast<void*>(&get_cached_editor_id);
		FlushInstructionCache(GetCurrentProcess(), &entries[kGetEditorIDSlot], sizeof(void*));
		DWORD ignored{};
		return VirtualProtect(&entries[kGetEditorIDSlot], sizeof(void*), protection, &ignored) != FALSE;
	}

	struct VTable { std::uintptr_t address; bool getter; };
	// 103 upstream form classes plus BGSMovableStatic's TESObjectSTAT subobject vtable.
	constexpr VTable kTables[] = {
		{0x0108E5FC,true},{0x010A4C04,true},{0x010A4F04,true},{0x010A4D74,true},{0x010A1834,true},
		{0x0108A08C,true},{0x010776AC,true},{0x0108795C,true},{0x01077804,true},{0x01078D84,true},
		{0x01078AFC,true},{0x010841B4,true},{0x01082024,true},{0x010847EC,true},{0x01084B0C,true},
		{0x01084D44,true},{0x010850B4,true},{0x01077B04,true},{0x01083944,true},{0x010853EC,true},
		{0x01080CAC,true},{0x010855BC,true},{0x01081DD4,true},{0x01082E3C,true},{0x010857AC,true},
		{0x01082A34,true},{0x01082C94,true},{0x01085C44,true},{0x010822B4,true},{0x010A5964,true},
		{0x0108331C,true},{0x01083134,true},{0x01076C1C,true},{0x010A2FD4,true},{0x010A34E4,true},
		{0x010810E4,true},{0x01081BAC,true},{0x01081604,true},{0x0108605C,true},{0x01083504,true},
		{0x01087084,true},{0x01086BB4,true},{0x01086924,true},{0x01080654,true},{0x01089424,false},
		{0x010D16D4,false},{0x010D201C,false},{0x010D8DBC,false},{0x010D702C,false},{0x010D8654,false},
		{0x010D783C,false},{0x010D82CC,false},{0x010D7BC4,false},{0x010D749C,false},{0x010D89CC,false},
		{0x010A6CCC,true},{0x010C4434,true},{0x010C453C,true},{0x010826D4,true},{0x01091884,true},
		{0x010836E4,true},{0x01089B1C,true},{0x01082834,true},{0x010813EC,true},{0x01081294,true},
		{0x010871EC,true},{0x0108D12C,true},{0x010A37CC,true},{0x010A1E6C,true},{0x01080A04,true},
		{0x010BF314,true},{0x0108A494,true},{0x0108A25C,true},{0x0108D3A4,true},{0x0108CDBC,true},
		{0x0108CFD4,true},{0x0108450C,true},{0x0108631C,true},{0x0108669C,true},{0x0108D694,true},
		{0x010864F4,true},{0x0108CB2C,true},{0x0108CCAC,true},{0x010A1FB4,true},{0x0108DA54,true},
		{0x010A19E4,true},{0x010A153C,true},{0x010A2D0C,true},{0x010A3AE4,true},{0x010A3C64,true},
		{0x010A1C64,true},{0x01081A44,true},{0x01080E7C,true},{0x0108D284,true},{0x010A3334,true},
		{0x0108E0D4,true},{0x01076E2C,true},{0x0108DF3C,true},{0x0108E2CC,true},{0x0108A61C,true},
		{0x0108A76C,true},{0x0108DD7C,true},{0x010A3184,true},{0x0108182C,false}
	};
	static_assert(sizeof(kTables) / sizeof(kTables[0]) == 104, "Expected 104 verified TESForm vtables");

	void write_log(const char* format, ...)
	{
		if (g_logFile == INVALID_HANDLE_VALUE) return;
		char line[1024];
		va_list args;
		va_start(args, format);
		const int length = _vsnprintf_s(line, sizeof(line), _TRUNCATE, format, args);
		va_end(args);
		if (length <= 0) return;
		DWORD written{};
		WriteFile(g_logFile, line, static_cast<DWORD>(length), &written, nullptr);
		WriteFile(g_logFile, "\r\n", 2, &written, nullptr);
		FlushFileBuffers(g_logFile);
	}

	void on_skse_message(SKSEMessagingInterface::Message* message)
	{
		if (!message || message->type != SKSEMessagingInterface::kMessage_DataLoaded) return;
		const auto getCachedID = [](std::uint32_t id) -> const char* {
			std::lock_guard<std::mutex> guard(g_lock);
			auto it = g_byID.find(id);
			return it == g_byID.end() ? "" : it->second.c_str();
		};
		const char* swordID = getCachedID(kIronSwordFormID);
		const char* actorTypeID = getCachedID(kActorTypeNPCFormID);
		const char* vendorWeaponID = getCachedID(kVendorWeaponFormID);
		std::size_t cacheCount{};
		{
			std::lock_guard<std::mutex> guard(g_lock);
			cacheCount = g_byID.size();
		}
		auto lookup = reinterpret_cast<LookupByEditorID>(reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr)) + kLookupByEditorID - kPreferredBase);
		const char* swordName = kIronSwordEditorID;
		const char* actorTypeName = kActorTypeNPCEditorID;
		const char* vendorWeaponName = kVendorWeaponEditorID;
		void* sword = lookup(&swordName);
		void* actorType = lookup(&actorTypeName);
		void* vendorWeapon = lookup(&vendorWeaponName);
		write_log("DataLoaded verification: cached EditorIDs=%llu", static_cast<unsigned long long>(cacheCount));
		write_log("GetFormEditorID(0x%08X)=\"%s\" expected=\"%s\" %s", kIronSwordFormID, swordID ? swordID : "<null>", kIronSwordEditorID, swordID && std::strcmp(swordID, kIronSwordEditorID) == 0 ? "PASS" : "FAIL");
		write_log("GetFormEditorID(0x%08X)=\"%s\" expected=\"%s\" %s", kActorTypeNPCFormID, actorTypeID ? actorTypeID : "<null>", kActorTypeNPCEditorID, actorTypeID && std::strcmp(actorTypeID, kActorTypeNPCEditorID) == 0 ? "PASS" : "FAIL");
		write_log("GetFormEditorID(0x%08X)=\"%s\" expected=\"%s\" %s", kVendorWeaponFormID, vendorWeaponID ? vendorWeaponID : "<null>", kVendorWeaponEditorID, vendorWeaponID && std::strcmp(vendorWeaponID, kVendorWeaponEditorID) == 0 ? "PASS" : "FAIL");
		write_log("LookupByEditorID(\"%s\")=%p formID=0x%08X expected=0x%08X %s", kIronSwordEditorID, sword, sword ? form_id(sword) : 0, kIronSwordFormID, sword && form_id(sword) == kIronSwordFormID ? "PASS" : "FAIL");
		write_log("LookupByEditorID(\"%s\")=%p formID=0x%08X expected=0x%08X %s", kActorTypeNPCEditorID, actorType, actorType ? form_id(actorType) : 0, kActorTypeNPCFormID, actorType && form_id(actorType) == kActorTypeNPCFormID ? "PASS" : "FAIL");
		write_log("LookupByEditorID(\"%s\")=%p formID=0x%08X expected=0x%08X %s", kVendorWeaponEditorID, vendorWeapon, vendorWeapon ? form_id(vendorWeapon) : 0, kVendorWeaponFormID, vendorWeapon && form_id(vendorWeapon) == kVendorWeaponFormID ? "PASS" : "FAIL");
	}

}

extern "C" __declspec(dllexport) const char* GetFormEditorID(std::uint32_t id)
{
	std::lock_guard<std::mutex> guard(g_lock);
	auto it = g_byID.find(id);
	return it == g_byID.end() ? "" : it->second.c_str();
}

extern "C" __declspec(dllexport) bool SKSEPlugin_Query(const SKSEInterface* skse, PluginInfo* info)
{
	if (!info) return false;
	info->infoVersion = PluginInfo::kInfoVersion;
	info->name = "po3_Tweaks_LE";
	info->version = 1;
	return skse && skse->runtimeVersion == kRuntimeLE && !skse->isEditor;
}

extern "C" __declspec(dllexport) bool SKSEPlugin_Load(const SKSEInterface* skse)
{
	if (!skse || skse->runtimeVersion != kRuntimeLE || skse->isEditor) return false;
	char logPath[MAX_PATH]{};
	const DWORD pathLength = GetEnvironmentVariableA("USERPROFILE", logPath, MAX_PATH);
	if (pathLength && pathLength < MAX_PATH) {
		strcat_s(logPath, "\\Documents\\My Games\\Skyrim\\SKSE\\po3_Tweaks.log");
		g_logFile = CreateFileA(logPath, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
	}
	auto base = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
	if (!install_lookup_detour(base)) return false;
	for (const auto& item : kTables) {
		auto* table = reinterpret_cast<void*>(base + item.address - kPreferredBase);
		if (!install_setter(table) || (item.getter && !install_getter(table))) return false;
	}
	auto* messaging = static_cast<SKSEMessagingInterface*>(skse->QueryInterface(kInterface_Messaging));
	if (!messaging || messaging->interfaceVersion < SKSEMessagingInterface::kInterfaceVersion || !messaging->RegisterListener(skse->GetPluginHandle(), "SKSE", &on_skse_message)) {
		write_log("ERROR: SKSE messaging listener registration failed; DataLoaded verification unavailable");
		return false;
	}
	write_log("Initialized; awaiting SKSE kMessage_DataLoaded (8)");
	return true;
}
