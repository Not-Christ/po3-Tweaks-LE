#pragma once

#include <Windows.h>
#include <ShlObj.h>

#include <cstdint>
#include <filesystem>
#include <functional>
#include <optional>
#include <string>

#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/spdlog.h>

#include "Memory_LE.h"

#ifdef ERROR
#undef ERROR
#endif

// Binary-exact SKSE 1.7.3 C++20/23-clean ABI declarations (verified against skse_1_07_03/src/skse/skse/PluginAPI.h)
using PluginHandle = std::uint32_t;

enum : std::uint32_t
{
	kPluginHandle_Invalid = 0xFFFFFFFFu
};

enum : std::uint32_t
{
	kInterface_Invalid = 0,
	kInterface_Scaleform,
	kInterface_Papyrus,
	kInterface_Serialization,
	kInterface_Task,
	kInterface_Messaging,
	kInterface_Max
};

struct SKSEInterface
{
	std::uint32_t skseVersion;
	std::uint32_t runtimeVersion;
	std::uint32_t editorVersion;
	std::uint32_t isEditor;
	void* (*QueryInterface)(std::uint32_t id);
	PluginHandle (*GetPluginHandle)(void);
	std::uint32_t (*GetReleaseIndex)(void);
};
static_assert(sizeof(SKSEInterface) == 0x1C);

struct SKSEMessagingInterface
{
	struct Message
	{
		const char*   sender;
		std::uint32_t type;
		std::uint32_t dataLen;
		void*         data;
	};

	using EventCallback = void (*)(Message* msg);

	enum : std::uint32_t
	{
		kInterfaceVersion = 2
	};

	enum : std::uint32_t
	{
		kMessage_PostLoad = 0,
		kMessage_PostPostLoad,
		kMessage_PreLoadGame,
		kMessage_PostLoadGame,
		kMessage_SaveGame,
		kMessage_DeleteGame,
		kMessage_InputLoaded,
		kMessage_NewGame,
		kMessage_DataLoaded
	};

	std::uint32_t interfaceVersion;
	bool (*RegisterListener)(PluginHandle listener, const char* sender, EventCallback handler);
	bool (*Dispatch)(PluginHandle sender, std::uint32_t messageType, void* data, std::uint32_t dataLen, const char* receiver);

	enum : std::uint32_t
	{
		kDispatcher_ModEvent = 0,
		kDispatcher_CameraEvent,
		kDispatcher_CrosshairEvent,
		kDispatcher_ActionEvent,
		kDispatcher_NiNodeUpdateEvent
	};

	void* (*GetEventDispatcher)(std::uint32_t dispatcherId);
};
static_assert(sizeof(SKSEMessagingInterface) == 0x10);

struct PluginInfo
{
	enum : std::uint32_t
	{
		kInfoVersion = 1
	};

	std::uint32_t infoVersion;
	const char*   name;
	std::uint32_t version;
};
static_assert(sizeof(PluginInfo) == 0x0C);

// Binary-exact SKSE 1.7.3 SKSESerializationInterface (verified against PluginAPI.h)
struct SKSESerializationInterface
{
	using EventCallback = void (*)(SKSESerializationInterface* intfc);
	using FormDeleteCallback = void (*)(std::uint64_t handle);

	std::uint32_t version;                                                               // +0x00
	void (*m_SetUniqueID)(PluginHandle plugin, std::uint32_t uid);                       // +0x04
	void (*m_SetRevertCallback)(PluginHandle plugin, EventCallback callback);            // +0x08
	void (*m_SetSaveCallback)(PluginHandle plugin, EventCallback callback);              // +0x0C
	void (*m_SetLoadCallback)(PluginHandle plugin, EventCallback callback);              // +0x10
	void (*m_SetFormDeleteCallback)(PluginHandle plugin, FormDeleteCallback callback);   // +0x14
	bool (*m_WriteRecord)(std::uint32_t type, std::uint32_t version, const void* buf, std::uint32_t length); // +0x18
	bool (*m_OpenRecord)(std::uint32_t type, std::uint32_t version);                     // +0x1C
	bool (*m_WriteRecordData)(const void* buf, std::uint32_t length);                    // +0x20
	bool (*m_GetNextRecordInfo)(std::uint32_t* type, std::uint32_t* version, std::uint32_t* length); // +0x24
	std::uint32_t (*m_ReadRecordData)(void* buf, std::uint32_t length);                  // +0x28
	bool (*m_ResolveHandle)(std::uint64_t handle, std::uint64_t* handleOut);             // +0x2C
	bool (*m_ResolveFormId)(std::uint32_t formId, std::uint32_t* formIdOut);             // +0x30

	bool OpenRecord(std::uint32_t a_type, std::uint32_t a_version) const { return m_OpenRecord(a_type, a_version); }
	bool WriteRecord(std::uint32_t a_type, std::uint32_t a_version, const void* a_buf, std::uint32_t a_len) const { return m_WriteRecord(a_type, a_version, a_buf, a_len); }
	bool WriteRecordData(const void* a_buf, std::uint32_t a_len) const { return m_WriteRecordData(a_buf, a_len); }
	template <class T>
	bool WriteRecordData(const T& a_val) const { return m_WriteRecordData(&a_val, sizeof(T)); }
	bool GetNextRecordInfo(std::uint32_t& a_type, std::uint32_t& a_version, std::uint32_t& a_len) const { return m_GetNextRecordInfo(&a_type, &a_version, &a_len); }
	std::uint32_t ReadRecordData(void* a_buf, std::uint32_t a_len) const { return m_ReadRecordData(a_buf, a_len); }
	template <class T>
	bool ReadRecordData(T& a_val) const { return m_ReadRecordData(&a_val, sizeof(T)) == sizeof(T); }
	bool ResolveFormID(std::uint32_t a_oldFormID, std::uint32_t& a_newFormID) const { return m_ResolveFormId(a_oldFormID, &a_newFormID); }
};
static_assert(sizeof(SKSESerializationInterface) == 0x34);

// Binary-exact SKSE 1.7.3 TaskDelegate & SKSETaskInterface (verified against PluginAPI.h)
class TaskDelegate
{
public:
	virtual void Run() = 0;
	virtual void Dispose() = 0;
};

struct SKSETaskInterface
{
	std::uint32_t version;                      // +0x00
	void (*m_AddTask)(TaskDelegate* task);      // +0x04
	void (*m_AddUITask)(TaskDelegate* task);    // +0x08

	void AddTask(TaskDelegate* a_task) const { m_AddTask(a_task); }
	void AddTask(std::function<void()> a_fn) const
	{
		class LambdaTask final : public TaskDelegate
		{
		public:
			explicit LambdaTask(std::function<void()> a_f) : _fn(std::move(a_f)) {}
			void Run() override { _fn(); }
			void Dispose() override { delete this; }
		private:
			std::function<void()> _fn;
		};
		m_AddTask(new LambdaTask(std::move(a_fn)));
	}
};
static_assert(sizeof(SKSETaskInterface) == 0x0C);

namespace SKSE
{
	// Hard rule (AGENTS.md): RUNTIME_VERSION_1_9_32_0 is 0x09200000 ((9 << 24) | (32 << 16)), NEVER 0x01090200.
	inline constexpr std::uint32_t RUNTIME_LE_1_9_32_0 = 0x09200000u;

	using SerializationInterface = SKSESerializationInterface;
	using TaskInterface = SKSETaskInterface;
	using MessagingInterface = SKSEMessagingInterface;

	namespace detail
	{
		inline PluginHandle                g_pluginHandle = kPluginHandle_Invalid;
		inline SKSEMessagingInterface*     g_messaging = nullptr;
		inline SKSESerializationInterface* g_serialization = nullptr;
		inline SKSETaskInterface*          g_task = nullptr;
		inline std::filesystem::path       g_logDir{};
	}

	namespace log
	{
		inline std::optional<std::filesystem::path> log_directory()
		{
			if (!detail::g_logDir.empty()) {
				return detail::g_logDir;
			}
			PWSTR docsPath = nullptr;
			if (SUCCEEDED(::SHGetKnownFolderPath(FOLDERID_Documents, 0, nullptr, &docsPath)) && docsPath) {
				std::filesystem::path p(docsPath);
				::CoTaskMemFree(docsPath);
				p /= "My Games";
				p /= "Skyrim";
				p /= "SKSE";
				std::error_code ec;
				std::filesystem::create_directories(p, ec);
				detail::g_logDir = p;
				return p;
			}
			return std::nullopt;
		}

		inline void Init(const char* a_logName)
		{
			if (auto dir = log_directory()) {
				auto path = *dir / (std::string(a_logName) + ".log");
				auto sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(path.string(), true);
				auto logger = std::make_shared<spdlog::logger>("global", std::move(sink));
				logger->set_level(spdlog::level::info);
				logger->flush_on(spdlog::level::info);
				logger->set_pattern("[%H:%M:%S.%e] [%l] %v");
				spdlog::set_default_logger(std::move(logger));
			}
		}
	}

	inline bool Init(const SKSEInterface* a_skse, const char* a_logName)
	{
		log::Init(a_logName);
		detail::g_pluginHandle = a_skse->GetPluginHandle();
		detail::g_messaging = static_cast<SKSEMessagingInterface*>(a_skse->QueryInterface(kInterface_Messaging));
		detail::g_serialization = static_cast<SKSESerializationInterface*>(a_skse->QueryInterface(kInterface_Serialization));
		detail::g_task = static_cast<SKSETaskInterface*>(a_skse->QueryInterface(kInterface_Task));
		return detail::g_messaging != nullptr;
	}

	inline SKSESerializationInterface* GetSerializationInterface() noexcept { return detail::g_serialization; }
	inline SKSETaskInterface*          GetTaskInterface() noexcept { return detail::g_task; }
	inline SKSEMessagingInterface*     GetMessagingInterface() noexcept { return detail::g_messaging; }
	inline PluginHandle                GetPluginHandle() noexcept { return detail::g_pluginHandle; }

	inline void SetSerializationUniqueID(std::uint32_t a_uid)
	{
		if (detail::g_serialization) {
			detail::g_serialization->m_SetUniqueID(detail::g_pluginHandle, a_uid);
		}
	}
	inline void SetSerializationSaveCallback(SKSESerializationInterface::EventCallback a_cb)
	{
		if (detail::g_serialization) {
			detail::g_serialization->m_SetSaveCallback(detail::g_pluginHandle, a_cb);
		}
	}
	inline void SetSerializationLoadCallback(SKSESerializationInterface::EventCallback a_cb)
	{
		if (detail::g_serialization) {
			detail::g_serialization->m_SetLoadCallback(detail::g_pluginHandle, a_cb);
		}
	}
	inline void SetSerializationRevertCallback(SKSESerializationInterface::EventCallback a_cb)
	{
		if (detail::g_serialization) {
			detail::g_serialization->m_SetRevertCallback(detail::g_pluginHandle, a_cb);
		}
	}

	inline bool RegisterMessagingListener(SKSEMessagingInterface::EventCallback a_callback)
	{
		if (!detail::g_messaging) {
			return false;
		}
		return detail::g_messaging->RegisterListener(detail::g_pluginHandle, "SKSE", a_callback);
	}

	// Send SKSE ModCallbackEvent ("KID_KeywordDistributionDone") via kDispatcher_ModEvent
	// Verified: EventDispatcher::SendEvent_Internal = 0x006EBC10 (__thiscall)
	inline void SendModCallbackEvent(const char* a_eventName, const char* a_strArg = "", float a_numArg = 0.0f, void* a_sender = nullptr)
	{
		if (!detail::g_messaging) {
			return;
		}
		void* dispatcher = detail::g_messaging->GetEventDispatcher(SKSEMessagingInterface::kDispatcher_ModEvent);
		if (!dispatcher) {
			return;
		}
		struct LEModCallbackEvent
		{
			RE::BSFixedString eventName;
			RE::BSFixedString strArg;
			float             numArg;
			void*             sender;
		};
		static_assert(sizeof(LEModCallbackEvent) == 0x10);
		LEModCallbackEvent ev{ RE::BSFixedString(a_eventName), RE::BSFixedString(a_strArg), a_numArg, a_sender };
		using SendEventFn = void(__thiscall*)(void*, void*);
		reinterpret_cast<SendEventFn>(0x006EBC10)(dispatcher, &ev);
	}

	// Safe VirtualProtect vtable slot writer for 32-bit TESV.exe
	inline std::uintptr_t WriteVFunc(std::uintptr_t a_vtableAddr, std::size_t a_slotIdx, std::uintptr_t a_newFn)
	{
		auto* slot = reinterpret_cast<std::uintptr_t*>(a_vtableAddr + a_slotIdx * sizeof(std::uintptr_t));
		DWORD oldProtect = 0;
		if (!::VirtualProtect(slot, sizeof(std::uintptr_t), PAGE_EXECUTE_READWRITE, &oldProtect)) {
			return 0;
		}
		const std::uintptr_t orig = *slot;
		*slot = a_newFn;
		::VirtualProtect(slot, sizeof(std::uintptr_t), oldProtect, &oldProtect);
		return orig;
	}

	// Safe VirtualProtect 5-byte relative CALL (E8 rel32) patcher for 32-bit TESV.exe.
	// Returns the previous absolute call target address (or 0 on failure).
	inline std::uintptr_t WriteCall5(std::uintptr_t a_site, std::uintptr_t a_newFn)
	{
		auto* bytes = reinterpret_cast<std::uint8_t*>(a_site);
		if (bytes[0] != 0xE8) {
			return 0;
		}
		DWORD oldProtect = 0;
		if (!::VirtualProtect(bytes, 5, PAGE_EXECUTE_READWRITE, &oldProtect)) {
			return 0;
		}
		const std::int32_t oldRel = *reinterpret_cast<std::int32_t*>(bytes + 1);
		const std::uintptr_t origTarget = a_site + 5 + static_cast<std::uintptr_t>(oldRel);
		const std::int32_t newRel = static_cast<std::int32_t>(a_newFn - (a_site + 5));
		*reinterpret_cast<std::int32_t*>(bytes + 1) = newRel;
		::VirtualProtect(bytes, 5, oldProtect, &oldProtect);
		::FlushInstructionCache(::GetCurrentProcess(), bytes, 5);
		return origTarget;
	}

	// Safe VirtualProtect 4-byte immediate writer (e.g. patching `push offset fn` immediate at site).
	// Returns previous 32-bit value.
	inline std::uintptr_t WriteImm32(std::uintptr_t a_addr, std::uintptr_t a_newVal)
	{
		auto* ptr = reinterpret_cast<std::uintptr_t*>(a_addr);
		DWORD oldProtect = 0;
		if (!::VirtualProtect(ptr, sizeof(std::uintptr_t), PAGE_EXECUTE_READWRITE, &oldProtect)) {
			return 0;
		}
		const std::uintptr_t orig = *ptr;
		*ptr = a_newVal;
		::VirtualProtect(ptr, sizeof(std::uintptr_t), oldProtect, &oldProtect);
		::FlushInstructionCache(::GetCurrentProcess(), ptr, sizeof(std::uintptr_t));
		return orig;
	}
}
