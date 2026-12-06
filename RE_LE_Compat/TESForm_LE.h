#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>

#include "Memory_LE.h"
#include "RTTI_LE.h"
#include "StringUtil_LE.h"

namespace RE
{
	using FormID = std::uint32_t;

	namespace BSContainer
	{
		enum class ForEachResult
		{
			kStop = 0,
			kContinue = 1
		};
	}

	// Exact Skyrim LE 1.9.32.0 FormType enum (verified against libSkyrim FormTypes.h & TESV.exe)
	enum class FormType : std::uint8_t
	{
		None = 0,
		PluginInfo = 1,
		FormGroup = 2,
		GameSetting = 3,
		Keyword = 4,
		LocationRefType = 5,
		Action = 6,
		TextureSet = 7,
		MenuIcon = 8,
		Global = 9,
		Class = 10,
		Faction = 11,
		HeadPart = 12,
		Eyes = 13,
		Race = 14,
		Sound = 15,
		AcousticSpace = 16,
		Skill = 17,
		MagicEffect = 18,
		Script = 19,
		LandTexture = 20,
		Enchantment = 21,
		Spell = 22,
		Scroll = 23,
		Activator = 24,
		TalkingActivator = 25,
		Armor = 26,
		Book = 27,
		Container = 28,
		Door = 29,
		Ingredient = 30,
		Light = 31,
		Misc = 32,
		Apparatus = 33,
		Static = 34,
		StaticCollection = 35,
		MovableStatic = 36,
		Grass = 37,
		Tree = 38,
		Flora = 39,
		Furniture = 40,
		Weapon = 41,
		Ammo = 42,
		NPC = 43,
		LeveledNPC = 44,
		KeyMaster = 45,
		AlchemyItem = 46,
		IdleMarker = 47,
		Note = 48,
		ConstructibleObject = 49,
		Projectile = 50,
		Hazard = 51,
		SoulGem = 52,
		LeveledItem = 53,
		Weather = 54,
		Climate = 55,
		ShaderParticleGeometryData = 56,
		ReferenceEffect = 57,
		Region = 58,
		Cell = 60,
		Reference = 61,
		ActorCharacter = 62,
		Package = 79,
		CombatStyle = 80,
		LeveledSpell = 82,
		Water = 84,
		EffectShader = 85,
		FormList = 91,
		Perk = 92,
		VoiceType = 98,
		ArmorAddon = 102,
		Location = 104,
		MusicType = 109,
		Shout = 119,
		EquipSlot = 120,
		Outfit = 124,
		ArtObject = 125,
		Max = 135
	};

	[[nodiscard]] inline std::string_view FormTypeToString(FormType a_type) noexcept
	{
		switch (a_type) {
		case FormType::Keyword:        return "KYWD";
		case FormType::Class:          return "CLAS";
		case FormType::Faction:        return "FACT";
		case FormType::Race:           return "RACE";
		case FormType::MagicEffect:    return "MGEF";
		case FormType::Enchantment:    return "ENCH";
		case FormType::Spell:          return "SPEL";
		case FormType::Scroll:         return "SCRL";
		case FormType::Activator:      return "ACTI";
		case FormType::Armor:          return "ARMO";
		case FormType::Book:           return "BOOK";
		case FormType::Ingredient:     return "INGR";
		case FormType::Misc:           return "MISC";
		case FormType::Weapon:         return "WEAP";
		case FormType::Ammo:           return "AMMO";
		case FormType::NPC:            return "NPC_";
		case FormType::LeveledNPC:     return "LVLN";
		case FormType::KeyMaster:      return "KEYM";
		case FormType::AlchemyItem:    return "ALCH";
		case FormType::SoulGem:        return "SLGM";
		case FormType::LeveledItem:    return "LVLI";
		case FormType::ActorCharacter: return "ACHR";
		case FormType::Package:        return "PACK";
		case FormType::CombatStyle:    return "CSTY";
		case FormType::LeveledSpell:   return "LVSP";
		case FormType::FormList:       return "FLST";
		case FormType::Perk:           return "PERK";
		case FormType::VoiceType:      return "VTYP";
		case FormType::ArmorAddon:     return "ARMA";
		case FormType::Location:       return "LCTN";
		case FormType::Shout:          return "SHOU";
		case FormType::Outfit:         return "OTFT";
		default:                       return "FORM";
		}
	}

	class TESFile
	{
	public:
		// Verified in TESFile::ctor (0x00446A00) & libSkyrim TESFile.h
		std::uint8_t pad00[0x20];       // +0x00
		char         fileName[0x104];   // +0x20
		std::uint8_t pad124[0x2E8];     // +0x124
		std::uint8_t compileIndex;      // +0x40C (init 0xFF; no ESLs on LE)
		std::uint8_t pad40D[0x27];      // +0x40D

		[[nodiscard]] std::string_view GetFilename() const noexcept { return fileName; }
		[[nodiscard]] bool             IsLight() const noexcept { return false; }

		[[nodiscard]] bool IsFormInMod(FormID a_formID) const noexcept
		{
			return compileIndex != 0xFF && ((a_formID >> 24) == compileIndex);
		}
	};
	static_assert(offsetof(TESFile, fileName) == 0x20);
	static_assert(offsetof(TESFile, compileIndex) == 0x40C);
	static_assert(sizeof(TESFile) == 0x434);

	struct TESFileArray
	{
		TESFile**    files;  // +0x00
		std::int32_t count;  // +0x04
	};
	static_assert(sizeof(TESFileArray) == 0x08);

	class TESFullName;

	// Verified in TESV.exe 1.9.32.0.8:
	//   size 0x14: vptr +0x00, sourceFiles +0x04, formFlags +0x08, formID +0x0C, formType +0x12
	//   LookupByID       = 0x00451A30
	//   LookupByEditorID = 0x00451B10
	//   GetFile          = 0x004515B0
	class TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::None;

		void*         vtable;       // +0x00
		TESFileArray* sourceFiles;  // +0x04
		std::uint32_t formFlags;    // +0x08
		FormID        formID;       // +0x0C
		std::uint16_t inGameFormFlags; // +0x10
		FormType      formType;     // +0x12
		std::uint8_t  pad13;        // +0x13

		[[nodiscard]] FormID   GetFormID() const noexcept { return formID; }
		[[nodiscard]] FormType GetFormType() const noexcept { return formType; }
		[[nodiscard]] bool     Is(FormType a_type) const noexcept { return formType == a_type; }
		[[nodiscard]] bool     IsDynamicForm() const noexcept { return (formID >> 24) == 0xFF; }
		[[nodiscard]] bool     IsDeleted() const noexcept { return (formFlags & 0x20u) != 0; }
		[[nodiscard]] bool     IsPlayer() const noexcept { return formID == 0x00000007u; }
		[[nodiscard]] bool     IsPlayerRef() const noexcept { return formID == 0x00000014u; }
		[[nodiscard]] FormID   GetLocalFormID() const noexcept { return formID & 0x00FFFFFFu; }

		[[nodiscard]] TESFile* GetFile(std::int32_t a_idx = -1) const
		{
			using Fn = TESFile*(__thiscall*)(const TESForm*, std::int32_t);
			return reinterpret_cast<Fn>(0x004515B0)(this, a_idx);
		}

		// Virtual slot 0x32 (+0xC8)
		[[nodiscard]] const char* GetFormEditorID() const
		{
			const auto fn = reinterpret_cast<const char*(__thiscall*)(const TESForm*)>(
				(*reinterpret_cast<std::uintptr_t* const*>(this))[0x32]);
			return fn ? fn(this) : "";
		}

		// Virtual slot 0x33 (+0xCC) — triggers po3_Tweaks.dll EditorID cache hook as well!
		bool SetFormEditorID(const char* a_str)
		{
			const auto fn = reinterpret_cast<bool(__thiscall*)(TESForm*, const char*)>(
				(*reinterpret_cast<std::uintptr_t**>(this))[0x33]);
			return fn ? fn(this, a_str) : false;
		}

		template <class T>
		[[nodiscard]] T* As()
		{
			static_assert(RTTITraits<T>::id != 0, "Missing RTTITraits specialization for T");
			return static_cast<T*>(RuntimeDynamicCast(this, RTTI::TESForm, RTTITraits<T>::id));
		}

		template <class T>
		[[nodiscard]] const T* As() const
		{
			static_assert(RTTITraits<T>::id != 0, "Missing RTTITraits specialization for T");
			return static_cast<const T*>(RuntimeDynamicCast(this, RTTI::TESForm, RTTITraits<T>::id));
		}

		[[nodiscard]] const char* GetName() const;

		[[nodiscard]] static TESForm* LookupByID(FormID a_formID)
		{
			using Fn = TESForm*(__cdecl*)(FormID);
			return reinterpret_cast<Fn>(0x00451A30)(a_formID);
		}

		template <class T>
		[[nodiscard]] static T* LookupByID(FormID a_formID)
		{
			auto* form = LookupByID(a_formID);
			return form ? form->As<T>() : nullptr;
		}

		[[nodiscard]] static TESForm* LookupByEditorID(std::string_view a_edid)
		{
			if (a_edid.empty()) {
				return nullptr;
			}
			std::string str(a_edid);
			const char* cstr = str.c_str();
			using Fn = TESForm*(__cdecl*)(const char* const*);
			return reinterpret_cast<Fn>(0x00451B10)(&cstr);
		}

		template <class T>
		[[nodiscard]] static T* LookupByEditorID(std::string_view a_edid)
		{
			auto* form = LookupByEditorID(a_edid);
			return form ? form->As<T>() : nullptr;
		}
	};
	static_assert(offsetof(TESForm, sourceFiles) == 0x04);
	static_assert(offsetof(TESForm, formFlags) == 0x08);
	static_assert(offsetof(TESForm, formID) == 0x0C);
	static_assert(offsetof(TESForm, formType) == 0x12);
	static_assert(sizeof(TESForm) == 0x14);

	template <> struct RTTITraits<TESForm> { static constexpr std::uintptr_t id = RTTI::TESForm; };

	class BGSKeyword;

	template <class T>
	class ConcreteFormFactory;

	// Verified in TESV.exe 1.9.32.0.8:
	//   IFormFactory table = 0x012E57B0
	//   GetFormFactoryByType = 0x00450B70
	//   CreateFormByType = 0x0043BDD0 (sets TLS tag, invokes vtable slot 1 (+0x04))
	class IFormFactory
	{
	public:
		// Virtual slot 0 is scalar deleting destructor; slot 1 (+0x04) is CreateImpl()!
		[[nodiscard]] TESForm* Create()
		{
			const auto fn = reinterpret_cast<TESForm*(__thiscall*)(IFormFactory*)>(
				(*reinterpret_cast<std::uintptr_t**>(this))[1]);
			return fn ? fn(this) : nullptr;
		}

		[[nodiscard]] static IFormFactory* GetFormFactoryByType(FormType a_type)
		{
			using Fn = IFormFactory*(__cdecl*)(std::uint8_t);
			return reinterpret_cast<Fn>(0x00450B70)(static_cast<std::uint8_t>(a_type));
		}

		template <class T>
		[[nodiscard]] static ConcreteFormFactory<T>* GetConcreteFormFactoryByType()
		{
			return static_cast<ConcreteFormFactory<T>*>(GetFormFactoryByType(T::FORMTYPE));
		}

		template <class T>
		[[nodiscard]] static T* CreateForm()
		{
			using Fn = TESForm*(__cdecl*)(std::uint8_t);
			auto* form = reinterpret_cast<Fn>(0x0043BDD0)(static_cast<std::uint8_t>(T::FORMTYPE));
			return static_cast<T*>(form);
		}
	};

	template <class T>
	class ConcreteFormFactory : public IFormFactory
	{
	public:
		[[nodiscard]] T* Create()
		{
			return IFormFactory::CreateForm<T>();
		}
	};

	// Verified in TESV.exe 1.9.32.0.8:
	//   Singleton pointer = 0x012E2CB8 (TESDataHandler::ctor 0x0043DE50)
	//   formArrays[0..134] = +0x008 (0x0C each -> keywords [4] = +0x038)
	//   modList = +0x694 (modInfoList +0x694, loadedModCount +0x69C, loadedMods[0xFF] +0x6A0)
	class TESDataHandler
	{
	public:
		struct ModList
		{
			BSSimpleList<TESFile*> modInfoList;      // +0x00 (+0x694)
			std::uint32_t          loadedModCount;   // +0x08 (+0x69C)
			TESFile*               loadedMods[0xFF]; // +0x0C (+0x6A0)
		};

		std::uint8_t        pad00[0x08];       // +0x000
		BSTArray<TESForm*>  formArrays[135];   // +0x008 .. +0x65C
		std::uint8_t        pad65C[0x38];      // +0x65C .. +0x694
		ModList             modList;           // +0x694

		[[nodiscard]] static TESDataHandler* GetSingleton() noexcept
		{
			return *reinterpret_cast<TESDataHandler**>(0x012E2CB8);
		}

		template <class T>
		[[nodiscard]] BSTArray<T*>& GetFormArray() noexcept
		{
			return reinterpret_cast<BSTArray<T*>&>(formArrays[static_cast<std::size_t>(T::FORMTYPE)]);
		}

		[[nodiscard]] const TESFile* LookupModByName(std::string_view a_modName) const noexcept
		{
			for (std::uint32_t i = 0; i < modList.loadedModCount && i < 0xFF; ++i) {
				if (const auto* file = modList.loadedMods[i]; file && REX::STR::IEQUALS(file->fileName, a_modName)) {
					return file;
				}
			}
			return nullptr;
		}

		[[nodiscard]] TESForm* LookupForm(FormID a_rawFormID, std::string_view a_modName) const
		{
			const auto* mod = LookupModByName(a_modName);
			if (!mod || mod->compileIndex == 0xFF) {
				return nullptr;
			}
			const FormID fullID = (static_cast<FormID>(mod->compileIndex) << 24) | (a_rawFormID & 0x00FFFFFFu);
			return TESForm::LookupByID(fullID);
		}
	};
	static_assert(offsetof(TESDataHandler, formArrays) == 0x008);
	static_assert(offsetof(TESDataHandler, formArrays) + 4 * sizeof(BSTArray<TESForm*>) == 0x038);
	static_assert(offsetof(TESDataHandler, modList) == 0x694);
	static_assert(offsetof(TESDataHandler, modList) + offsetof(TESDataHandler::ModList, loadedMods) == 0x6A0);
}

// FormType formatter for std::format / spdlog
template <>
struct std::formatter<RE::FormType> : std::formatter<std::uint32_t>
{
	auto format(RE::FormType a_type, std::format_context& a_ctx) const
	{
		return std::formatter<std::uint32_t>::format(static_cast<std::uint32_t>(a_type), a_ctx);
	}
};

namespace std
{
	inline std::string to_string(RE::FormType a_type)
	{
		return std::to_string(static_cast<std::uint32_t>(a_type));
	}
}
