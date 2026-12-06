#pragma once

#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <optional>
#include <vector>

#include "Forms_LE.h"

namespace RE
{
	class NiAVObject;
	class BGSLoadFormBuffer;
	class AIProcess;
	class ItemList;

	// =========================================================================
	// Supporting Forms (SPID) — all offsets verified in TESV.exe 1.9.32.0.8
	// =========================================================================

	// TESClass (kTypeID = 10, vtable 0x010A4C04)
	// Verified in TESClass::Load (0x0055BC30): DATA chunk (36 bytes) at +0x30
	class TESClass : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::Class;

		struct SkillWeights
		{
			std::uint8_t oneHanded;   // +0x00 (+0x36)
			std::uint8_t twoHanded;   // +0x01 (+0x37)
			std::uint8_t archery;     // +0x02 (+0x38)
			std::uint8_t block;       // +0x03 (+0x39)
			std::uint8_t smithing;    // +0x04 (+0x3A)
			std::uint8_t heavyArmor;  // +0x05 (+0x3B)
			std::uint8_t lightArmor;  // +0x06 (+0x3C)
			std::uint8_t pickpocket;  // +0x07 (+0x3D)
			std::uint8_t lockpicking; // +0x08 (+0x3E)
			std::uint8_t sneak;       // +0x09 (+0x3F)
			std::uint8_t alchemy;     // +0x0A (+0x40)
			std::uint8_t speech;      // +0x0B (+0x41)
			std::uint8_t alteration;  // +0x0C (+0x42)
			std::uint8_t conjuration; // +0x0D (+0x43)
			std::uint8_t destruction; // +0x0E (+0x44)
			std::uint8_t illusion;    // +0x0F (+0x45)
			std::uint8_t restoration; // +0x10 (+0x46)
			std::uint8_t enchanting;  // +0x11 (+0x47)
		};
		static_assert(sizeof(SkillWeights) == 18);

		struct CLASS_DATA
		{
			std::uint32_t unk00;                 // +0x00 (+0x30)
			std::int8_t   teaches;               // +0x04 (+0x34)
			std::uint8_t  maximumTrainingLevel;  // +0x05 (+0x35)
			SkillWeights  skillWeights;          // +0x06 (+0x36)
			float         bleedoutDefault;       // +0x18 (+0x48)
			std::uint32_t voicePoints;           // +0x1C (+0x4C)
			std::uint8_t  attributeWeights[3];   // +0x20 (+0x50)
			std::uint8_t  pad23;                 // +0x23 (+0x53)
		};
		static_assert(sizeof(CLASS_DATA) == 0x24);

		std::uint8_t pad14[0x1C]; // +0x14 (TESFullName + TESDescription + TESTexture)
		CLASS_DATA   data;        // +0x30
	};
	static_assert(offsetof(TESClass, data) == 0x30);
	static_assert(offsetof(TESClass, data) + offsetof(TESClass::CLASS_DATA, skillWeights) == 0x36);
	static_assert(sizeof(TESClass) == 0x54);
	template <> struct RTTITraits<TESClass> { static constexpr std::uintptr_t id = RTTI::TESClass; };

	class TESCombatStyle : public TESForm { public: static constexpr auto FORMTYPE = FormType::CombatStyle; };
	class TESPackage : public TESForm { public: static constexpr auto FORMTYPE = FormType::Package; };
	class TESShout : public TESForm { public: static constexpr auto FORMTYPE = FormType::Shout; };
	class TESLevSpell : public TESForm { public: static constexpr auto FORMTYPE = FormType::LeveledSpell; };
	template <> struct RTTITraits<TESCombatStyle> { static constexpr std::uintptr_t id = RTTI::TESCombatStyle; };
	template <> struct RTTITraits<TESPackage> { static constexpr std::uintptr_t id = RTTI::TESPackage; };
	template <> struct RTTITraits<TESShout> { static constexpr std::uintptr_t id = RTTI::TESShout; };
	template <> struct RTTITraits<TESLevSpell> { static constexpr std::uintptr_t id = RTTI::TESLevSpell; };

	// BGSOutfit (kTypeID = 124, vtable 0x01081A44, size 0x20)
	// Verified in BGSOutfit::ClearData (0x00493660)
	class BGSOutfit : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::Outfit;

		BSTArray<TESForm*> outfitItems; // +0x14
	};
	static_assert(offsetof(BGSOutfit, outfitItems) == 0x14);
	static_assert(sizeof(BGSOutfit) == 0x20);
	template <> struct RTTITraits<BGSOutfit> { static constexpr std::uintptr_t id = RTTI::BGSOutfit; };

	// TESObjectARMA (kTypeID = 102, primary vtable 0x0108450C)
	// Verified in TESObjectARMA::InitItem (0x004A1440)
	class TESObjectARMA : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::ArmorAddon;

		TESRaceForm        raceForm;         // +0x14 (race +0x18)
		std::uint8_t       pad1C[0x98];      // +0x1C
		BSTArray<TESRace*> additionalRaces;  // +0xB4

		[[nodiscard]] bool IsValidRace(const TESRace* a_sourceRace) const noexcept
		{
			if (!a_sourceRace) {
				return false;
			}
			if (raceForm.race == a_sourceRace) {
				return true;
			}
			// DefaultRace (0x00000019) matches all races
			if (raceForm.race && raceForm.race->formID == 0x00000019u) {
				return true;
			}
			for (const auto* r : additionalRaces) {
				if (r == a_sourceRace) {
					return true;
				}
			}
			return false;
		}
	};
	static_assert(offsetof(TESObjectARMA, raceForm) == 0x14);
	static_assert(offsetof(TESObjectARMA, additionalRaces) == 0xB4);
	template <> struct RTTITraits<TESObjectARMA> { static constexpr std::uintptr_t id = RTTI::TESObjectARMA; };

	// TESObjectCELL (kTypeID = 60)
	// Verified in TESObjectCELL::IsAttached (0x004312C0): cellState at +0x30
	class TESObjectCELL : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::Cell;

		std::uint8_t pad14[0x1C]; // +0x14
		std::uint8_t cellState;   // +0x30

		[[nodiscard]] bool IsAttached() const
		{
			using Fn = bool(__stdcall*)(const TESObjectCELL*, bool);
			return reinterpret_cast<Fn>(0x004312C0)(this, false);
		}
	};
	static_assert(offsetof(TESObjectCELL, cellState) == 0x30);
	template <> struct RTTITraits<TESObjectCELL> { static constexpr std::uintptr_t id = RTTI::TESObjectCELL; };

	// =========================================================================
	// TESNPC (kTypeID = 43, primary vtable 0x010A5964, COL offset = 0x0)
	// All subobject and member offsets verified in TESNPC::ctor (0x00563390),
	// TESNPC::InitDefaults (0x00562B60), and TESNPC::InitItemImpl (0x005689A0).
	// =========================================================================
	class TESNPC : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::NPC;
		static constexpr std::uintptr_t VTABLE_PRIMARY = 0x010A5964;

		struct Skills
		{
			enum : std::uint32_t
			{
				kOneHanded = 0,
				kTwoHanded = 1,
				kMarksman = 2,
				kBlock = 3,
				kSmithing = 4,
				kHeavyArmor = 5,
				kLightArmor = 6,
				kPickpocket = 7,
				kLockpicking = 8,
				kSneak = 9,
				kAlchemy = 10,
				kSpeechcraft = 11,
				kAlteration = 12,
				kConjuration = 13,
				kDestruction = 14,
				kIllusion = 15,
				kRestoration = 16,
				kEnchanting = 17,
				kTotal = 18
			};

			std::uint8_t  values[18];       // +0x00 (+0xE0)
			std::uint8_t  skillOffsets[18]; // +0x12 (+0xF2)
			std::uint16_t health;           // +0x24 (+0x104)
			std::uint16_t magicka;          // +0x26 (+0x106)
			std::uint16_t stamina;          // +0x28 (+0x108)
			std::uint16_t pad2A;            // +0x2A (+0x10A)
		};
		static_assert(sizeof(Skills) == 0x2C);

		std::uint8_t              pad14[0x0C];       // +0x14 (TESBoundObject)
		TESActorBaseData          actorBaseData;     // +0x20 (size 0x38)
		TESContainer              container;         // +0x58 (size 0x0C)
		TESSpellList              spellList;         // +0x64 (size 0x08)
		TESAIForm                 aiForm;            // +0x6C (size 0x18)
		TESFullName               fullName;          // +0x84 (size 0x08)
		std::uint8_t              actorValueOwner[4];// +0x8C (size 0x04)
		std::uint8_t              destructible[8];   // +0x90 (size 0x08)
		BGSSkinForm               skinForm;          // +0x98 (size 0x08; skin at +0x9C)
		BGSKeywordForm            keywordForm;       // +0xA0 (size 0x0C)
		std::uint8_t              attackDataForm[8]; // +0xAC (size 0x08)
		BGSPerkRankArray          perkArray;         // +0xB4 (size 0x0C)
		TESRaceForm               raceForm;          // +0xC0 (size 0x08; race at +0xC4)
		BGSOverridePackCollection overridePacks;     // +0xC8 (size 0x14)
		void*                     menuEventSinkVtbl; // +0xDC (size 0x04)
		Skills                    playerSkills;      // +0xE0 (size 0x2C)
		TESClass*                 npcClass;          // +0x10C
		void*                     headRelatedData;   // +0x110
		BGSListForm*              giftFilter;        // +0x114
		TESCombatStyle*           combatStyle;       // +0x118
		std::uint32_t             fileOffset;        // +0x11C
		TESRace*                  originalRace;      // +0x120
		TESNPC*                   faceNPC;           // +0x124
		float                     height;            // +0x128
		float                     weight;            // +0x12C
		void*                     sounds;            // +0x130
		BSFixedString             shortName;         // +0x134
		TESObjectARMO*            farSkin;           // +0x138
		BGSOutfit*                defaultOutfit;     // +0x13C
		BGSOutfit*                sleepOutfit;       // +0x140
		BGSListForm*              defaultPackList;   // +0x144
		TESFaction*               crimeFaction;      // +0x148

		// Convenience accessors matching CommonLibSSE SPID usage
		[[nodiscard]] std::uint16_t       GetLevel() const { return actorBaseData.GetLevel(); }
		[[nodiscard]] SEX                 GetSex() const noexcept { return actorBaseData.GetSex(); }
		[[nodiscard]] bool                IsUnique() const noexcept { return actorBaseData.IsUnique(); }
		[[nodiscard]] bool                HasPCLevelMult() const noexcept { return actorBaseData.HasPCLevelMult(); }
		[[nodiscard]] bool                IsSummonable() const noexcept { return actorBaseData.IsSummonable(); }
		[[nodiscard]] bool                IsInFaction(const TESFaction* a_faction) const noexcept { return actorBaseData.IsInFaction(a_faction); }
		[[nodiscard]] TESCombatStyle*     GetCombatStyle() const noexcept { return combatStyle; }
		[[nodiscard]] TESSpellList::SpellData* GetSpellList() { return spellList.GetOrCreateSpellData(); }
		[[nodiscard]] const TESSpellList::SpellData* GetSpellList() const noexcept { return spellList.actorEffects; }

		[[nodiscard]] bool                HasKeyword(const BGSKeyword* a_kw) const noexcept { return keywordForm.HasKeyword(a_kw); }
		bool                              AddKeyword(BGSKeyword* a_kw) { return keywordForm.AddKeyword(a_kw); }
		bool                              AddKeywords(const std::vector<BGSKeyword*>& a_kws) { return keywordForm.AddKeywords(a_kws); }
		bool                              RemoveKeywords(const std::vector<BGSKeyword*>& a_kws) { return keywordForm.RemoveKeywords(a_kws); }
		[[nodiscard]] std::uint32_t       GetNumKeywords() const noexcept { return keywordForm.GetNumKeywords(); }
		template <class Fn>
		void                              ForEachKeyword(Fn&& a_fn) const { keywordForm.ForEachKeyword(std::forward<Fn>(a_fn)); }

		[[nodiscard]] std::optional<std::uint32_t> GetPerkIndex(const BGSPerk* a_perk) const noexcept { return perkArray.GetPerkIndex(a_perk); }
		bool                              AddPerks(const std::vector<BGSPerk*>& a_perks, std::int8_t a_rank = 1) { return perkArray.AddPerks(a_perks, a_rank); }
		bool                              RemovePerks(const std::vector<BGSPerk*>& a_perks) { return perkArray.RemovePerks(a_perks); }

		bool                              AddObjectsToContainer(const std::map<TESBoundObject*, std::int32_t>& a_objects, TESForm* a_owner = nullptr)
		{
			return container.AddObjectsToContainer(a_objects, a_owner);
		}

		void SetDefaultOutfit(BGSOutfit* a_outfit)
		{
			using Fn = void(__thiscall*)(TESNPC*, BGSOutfit*);
			reinterpret_cast<Fn>(0x005610B0)(this, a_outfit);
		}

		void SetSleepOutfit(BGSOutfit* a_outfit)
		{
			using Fn = void(__thiscall*)(TESNPC*, BGSOutfit*);
			reinterpret_cast<Fn>(0x005610D0)(this, a_outfit);
		}
	};
	static_assert(offsetof(TESNPC, actorBaseData) == 0x20);
	static_assert(offsetof(TESNPC, container) == 0x58);
	static_assert(offsetof(TESNPC, spellList) == 0x64);
	static_assert(offsetof(TESNPC, aiForm) == 0x6C);
	static_assert(offsetof(TESNPC, fullName) == 0x84);
	static_assert(offsetof(TESNPC, skinForm) == 0x98);
	static_assert(offsetof(TESNPC, keywordForm) == 0xA0);
	static_assert(offsetof(TESNPC, perkArray) == 0xB4);
	static_assert(offsetof(TESNPC, raceForm) == 0xC0);
	static_assert(offsetof(TESNPC, overridePacks) == 0xC8);
	static_assert(offsetof(TESNPC, playerSkills) == 0xE0);
	static_assert(offsetof(TESNPC, npcClass) == 0x10C);
	static_assert(offsetof(TESNPC, combatStyle) == 0x118);
	static_assert(offsetof(TESNPC, defaultOutfit) == 0x13C);
	static_assert(offsetof(TESNPC, sleepOutfit) == 0x140);
	static_assert(offsetof(TESNPC, defaultPackList) == 0x144);
	static_assert(offsetof(TESNPC, crimeFaction) == 0x148);
	template <> struct RTTITraits<TESNPC> { static constexpr std::uintptr_t id = RTTI::TESNPC; };

	// =========================================================================
	// ExtraDataList & InventoryChanges — verified in TESV.exe 1.9.32.0.8
	// =========================================================================
	enum class ExtraDataType : std::uint8_t
	{
		kNone = 0x00,
		kContainerChanges = 0x15,
		kWorn = 0x16,
		kLeveledCreature = 0x2D,
		kOutfitItem = 0x8E,
		kUnkBF = 0xBF
	};

	class BSExtraData
	{
	public:
		void*        vtable; // +0x00
		BSExtraData* next;   // +0x04
	};
	static_assert(sizeof(BSExtraData) == 0x08);

	// Verified in ExtraLeveledCreature::ctor (0x004225C0) & GetType (0x0049B360 -> 45 = 0x2D)
	class ExtraLeveledCreature : public BSExtraData
	{
	public:
		static constexpr auto EXTRADATATYPE = ExtraDataType::kLeveledCreature;

		TESNPC* originalBase; // +0x08
		TESNPC* templateBase; // +0x0C
	};
	static_assert(offsetof(ExtraLeveledCreature, originalBase) == 0x08);
	static_assert(offsetof(ExtraLeveledCreature, templateBase) == 0x0C);
	static_assert(sizeof(ExtraLeveledCreature) == 0x10);

	// Verified in ExtraDataList::GetExtraOutfitItem (0x0040C160 -> 0x8E) & AddWornOutfit (0x004DC660)
	class ExtraOutfitItem : public BSExtraData
	{
	public:
		static constexpr auto EXTRADATATYPE = ExtraDataType::kOutfitItem;

		FormID id; // +0x08
	};
	static_assert(offsetof(ExtraOutfitItem, id) == 0x08);
	static_assert(sizeof(ExtraOutfitItem) == 0x0C);

	class ExtraWorn : public BSExtraData
	{
	public:
		static constexpr auto EXTRADATATYPE = ExtraDataType::kWorn;
	};
	static_assert(sizeof(ExtraWorn) == 0x08);

	// Verified in TESV.exe (ExtraDataList::GetByType = 0x0040A8A0)
	class ExtraDataList
	{
	public:
		BSExtraData* data;         // +0x00
		void*        presenceBits; // +0x04

		[[nodiscard]] BSExtraData* GetByType(ExtraDataType a_type) const
		{
			using Fn = BSExtraData*(__thiscall*)(const ExtraDataList*, std::uint8_t);
			return reinterpret_cast<Fn>(0x0040A8A0)(this, static_cast<std::uint8_t>(a_type));
		}

		template <class T>
		[[nodiscard]] T* GetByType() const
		{
			return static_cast<T*>(GetByType(T::EXTRADATATYPE));
		}
	};
	static_assert(sizeof(ExtraDataList) == 0x08);

	// Verified in AddWornOutfit (0x004DC660) & InitOutfitItems (0x004838C0)
	class InventoryEntryData
	{
	public:
		TESBoundObject*              object;     // +0x00
		BSSimpleList<ExtraDataList*>* extraLists; // +0x04
		std::int32_t                 countDelta; // +0x08
	};
	static_assert(offsetof(InventoryEntryData, object) == 0x00);
	static_assert(offsetof(InventoryEntryData, extraLists) == 0x04);
	static_assert(offsetof(InventoryEntryData, countDelta) == 0x08);
	static_assert(sizeof(InventoryEntryData) == 0x0C);

	class InventoryChanges
	{
	public:
		BSSimpleList<InventoryEntryData*>* entryList; // +0x00

		void InitOutfitItems(BGSOutfit* a_outfit, std::uint16_t a_npcLevel)
		{
			using Fn = void(__thiscall*)(InventoryChanges*, BGSOutfit*, std::uint16_t);
			reinterpret_cast<Fn>(0x004838C0)(this, a_outfit, a_npcLevel);
		}
	};
	static_assert(offsetof(InventoryChanges, entryList) == 0x00);
	static_assert(sizeof(InventoryChanges) == 0x04);

	// =========================================================================
	// TESObjectREFR, Actor, Character, PlayerCharacter — verified in TESV.exe
	// =========================================================================
	class TESObjectREFR;

	struct ObjectRefHandle
	{
		std::uint32_t nativeHandle{ 0 };

		[[nodiscard]] NiPointer<TESObjectREFR> get() const
		{
			NiPointer<TESObjectREFR> out{};
			using Fn = bool(__cdecl*)(const std::uint32_t*, NiPointer<TESObjectREFR>*);
			reinterpret_cast<Fn>(0x004A9180)(&nativeHandle, &out);
			return out;
		}
	};
	static_assert(sizeof(ObjectRefHandle) == 0x04);

	class TESObjectREFR : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::Reference;

		struct RecordFlags
		{
			enum : std::uint32_t
			{
				kStartsDead = 1u << 10, // 0x400
				kDisabled = 1u << 11    // 0x800
			};
		};

		std::uint8_t    handleRefObj[0x10]; // +0x14 (BSHandleRefObject + BSTEventSink)
		TESBoundObject* baseForm;           // +0x24
		std::uint8_t    pad28[0x18];        // +0x28 (rot + pos)
		TESObjectCELL*  parentCell;         // +0x40
		std::uint32_t   loadedState;        // +0x44
		ExtraDataList   extraList;          // +0x48

		[[nodiscard]] bool           IsDisabled() const noexcept { return (formFlags & RecordFlags::kDisabled) != 0; }
		[[nodiscard]] TESObjectCELL* GetParentCell() const noexcept { return parentCell; }

		// Virtual slot 0x3C (+0xF0) — verified in Papyrus GetEditorLocation (0x00902D40)
		[[nodiscard]] BGSLocation* GetEditorLocation() const
		{
			const auto fn = reinterpret_cast<BGSLocation*(__thiscall*)(const TESObjectREFR*)>(
				(*reinterpret_cast<std::uintptr_t* const*>(this))[0x3C]);
			return fn ? fn(this) : nullptr;
		}

		// Virtual slot 0x5E (+0x178) — verified in Character[0x5E] = 0x00730AB0
		[[nodiscard]] bool IsChild() const
		{
			const auto fn = reinterpret_cast<bool(__thiscall*)(const TESObjectREFR*)>(
				(*reinterpret_cast<std::uintptr_t* const*>(this))[0x5E]);
			return fn ? fn(this) : false;
		}

		// Virtual slot 0x70 (+0x1C0) — verified in Actor::InitLoadGame (0x006CB4F0)
		[[nodiscard]] NiAVObject* Get3D() const
		{
			const auto fn = reinterpret_cast<NiAVObject*(__thiscall*)(const TESObjectREFR*)>(
				(*reinterpret_cast<std::uintptr_t* const*>(this))[0x70]);
			return fn ? fn(this) : nullptr;
		}
		[[nodiscard]] bool Is3DLoaded() const { return Get3D() != nullptr; }

		[[nodiscard]] ObjectRefHandle GetHandle() const
		{
			ObjectRefHandle h{};
			using Fn = std::uint32_t*(__thiscall*)(const TESObjectREFR*, std::uint32_t*);
			reinterpret_cast<Fn>(0x006BD6C0)(this, &h.nativeHandle);
			return h;
		}

		[[nodiscard]] InventoryChanges* GetInventoryChanges() const
		{
			using Fn = InventoryChanges*(__cdecl*)(const TESObjectREFR*);
			return reinterpret_cast<Fn>(0x00477780)(this);
		}

		void InitInventoryIfRequired(bool a_ignoreLock = false)
		{
			using Fn = void(__cdecl*)(TESObjectREFR*, bool);
			reinterpret_cast<Fn>(0x004838F0)(this, a_ignoreLock);
		}

		void RemoveOutfitItems(BGSOutfit* a_outfit)
		{
			using Fn = void(__thiscall*)(TESObjectREFR*, BGSOutfit*);
			reinterpret_cast<Fn>(0x004D8210)(this, a_outfit);
		}

		[[nodiscard]] bool HasOutfitItems(BGSOutfit* a_outfit) const
		{
			using Fn = bool(__thiscall*)(const TESObjectREFR*, BGSOutfit*);
			return reinterpret_cast<Fn>(0x004D82F0)(this, a_outfit);
		}

		void AddWornOutfit(BGSOutfit* a_outfit, bool a_forceUpdate)
		{
			using Fn = void(__thiscall*)(TESObjectREFR*, BGSOutfit*, bool);
			reinterpret_cast<Fn>(0x004DC660)(this, a_outfit, a_forceUpdate);
		}

		[[nodiscard]] const char* GetName() const
		{
			if (baseForm) {
				return baseForm->GetName();
			}
			return "";
		}
	};
	static_assert(offsetof(TESObjectREFR, baseForm) == 0x24);
	static_assert(offsetof(TESObjectREFR, parentCell) == 0x40);
	static_assert(offsetof(TESObjectREFR, extraList) == 0x48);
	template <> struct RTTITraits<TESObjectREFR> { static constexpr std::uintptr_t id = RTTI::TESObjectREFR; };

	class Actor : public TESObjectREFR
	{
	public:
		static constexpr auto FORMTYPE = FormType::ActorCharacter;

		std::uint8_t  pad50[0x2C];    // +0x50
		std::uint32_t boolBits;       // +0x7C (0x04000000 = kPlayerTeammate, verified in 0x008DC030)
		std::uint8_t  pad80[0x08];    // +0x80
		AIProcess*    currentProcess; // +0x88 (verified in 0x006BDF60 / 0x006CB4F0)
		std::uint8_t  pad8C[0xA4];    // +0x8C
		TESRace*      race;           // +0x130 (verified in Character[0x5E] 0x00730AB0)
		std::uint8_t  pad134[0x06];   // +0x134
		std::uint8_t  boolFlags;      // +0x13A (0x01 = kCommandedActor/summoned, verified in 0x008DCB20)
		std::uint8_t  pad13B;         // +0x13B

		[[nodiscard]] TESNPC* GetActorBase() const noexcept
		{
			if (baseForm && baseForm->Is(FormType::NPC)) {
				return reinterpret_cast<TESNPC*>(baseForm);
			}
			return nullptr;
		}

		[[nodiscard]] TESRace* GetRace() const noexcept
		{
			if (race) {
				return race;
			}
			const auto* base = GetActorBase();
			return base ? base->raceForm.race : nullptr;
		}

		[[nodiscard]] bool IsPlayerTeammate() const noexcept { return (boolBits & 0x04000000u) != 0; }
		[[nodiscard]] bool IsSummoned() const noexcept { return (boolFlags & 0x01u) != 0; }
		[[nodiscard]] bool IsLeveled() const { return extraList.GetByType<ExtraLeveledCreature>() != nullptr; }

		// Virtual slot 0x99 (+0x264) — verified in UpdateWornGear (0x005637E0)
		[[nodiscard]] bool IsDead(bool a_notEssential = true) const
		{
			const auto fn = reinterpret_cast<bool(__thiscall*)(const Actor*, bool)>(
				(*reinterpret_cast<std::uintptr_t* const*>(this))[0x99]);
			return fn ? fn(this, a_notEssential) : false;
		}

		[[nodiscard]] std::uint16_t GetLevel() const
		{
			using Fn = std::uint16_t(__thiscall*)(const Actor*);
			return reinterpret_cast<Fn>(0x006A7320)(this);
		}

		[[nodiscard]] bool HasPerk(const BGSPerk* a_perk) const
		{
			using Fn = bool(__thiscall*)(const Actor*, const BGSPerk*);
			return reinterpret_cast<Fn>(0x006AA190)(this, a_perk);
		}

		void CastPermanentMagic(bool a_castItemEnchantments, bool a_castActorBaseSpells, bool a_castRaceSpells, bool a_castWornEnchantments)
		{
			using Fn = void(__thiscall*)(Actor*, bool, bool, bool, bool);
			reinterpret_cast<Fn>(0x006EA9F0)(this, a_castItemEnchantments, a_castActorBaseSpells, a_castRaceSpells, a_castWornEnchantments);
		}

		void Update3DModel()
		{
			using Fn = void(__thiscall*)(Actor*, bool);
			reinterpret_cast<Fn>(0x00730EE0)(this, false);
		}
	};
	static_assert(offsetof(Actor, boolBits) == 0x7C);
	static_assert(offsetof(Actor, currentProcess) == 0x88);
	static_assert(offsetof(Actor, race) == 0x130);
	static_assert(offsetof(Actor, boolFlags) == 0x13A);
	template <> struct RTTITraits<Actor> { static constexpr std::uintptr_t id = RTTI::Actor; };

	// Character (primary vtable 0x010D16D4, COL offset = 0x0)
	class Character : public Actor
	{
	public:
		static constexpr std::uintptr_t VTABLE_PRIMARY = 0x010D16D4;
	};
	template <> struct RTTITraits<Character> { static constexpr std::uintptr_t id = RTTI::Character; };

	// PlayerCharacter (singleton pointer 0x01B2E8E4)
	class PlayerCharacter : public Character
	{
	public:
		[[nodiscard]] static PlayerCharacter* GetSingleton() noexcept
		{
			return *reinterpret_cast<PlayerCharacter**>(0x01B2E8E4);
		}
	};
	template <> struct RTTITraits<PlayerCharacter> { static constexpr std::uintptr_t id = RTTI::PlayerCharacter; };

	// =========================================================================
	// Singletons & Events — verified in TESV.exe 1.9.32.0.8
	// =========================================================================

	// ActorEquipManager (singleton pointer 0x012E5FAC, EquipObject = 0x006EF3E0)
	class ActorEquipManager
	{
	public:
		[[nodiscard]] static ActorEquipManager* GetSingleton() noexcept
		{
			return *reinterpret_cast<ActorEquipManager**>(0x012E5FAC);
		}

		void EquipObject(Actor* a_actor, TESBoundObject* a_object, ExtraDataList* a_extraData = nullptr,
			std::uint32_t a_count = 1, const BGSEquipSlot* a_slot = nullptr,
			bool a_queueEquip = true, bool a_forceEquip = false, bool a_playSounds = true, bool a_applyNow = false)
		{
			using Fn = void(__thiscall*)(ActorEquipManager*, Actor*, TESBoundObject*, ExtraDataList*,
				std::uint32_t, const BGSEquipSlot*, bool, bool, bool, bool);
			reinterpret_cast<Fn>(0x006EF3E0)(this, a_actor, a_object, a_extraData, a_count, a_slot,
				a_queueEquip, a_forceEquip, a_playSounds, a_applyNow);
		}
	};

	// BGSSaveLoadGame (singleton pointer 0x01B2E38C, GetChange = 0x006781E0)
	class BGSSaveLoadGame
	{
	public:
		[[nodiscard]] static BGSSaveLoadGame* GetSingleton() noexcept
		{
			return *reinterpret_cast<BGSSaveLoadGame**>(0x01B2E38C);
		}

		[[nodiscard]] bool GetChange(TESForm* a_form, std::uint32_t a_flag) const
		{
			using Fn = bool(__thiscall*)(const BGSSaveLoadGame*, TESForm*, std::uint32_t);
			return reinterpret_cast<Fn>(0x006781E0)(this, a_form, a_flag);
		}
	};

	// ConsoleLog / ConsoleManager (singleton pointer 0x01B10B58, VPrint = 0x008486F0)
	class ConsoleLog
	{
	public:
		[[nodiscard]] static ConsoleLog* GetSingleton() noexcept
		{
			return *reinterpret_cast<ConsoleLog**>(0x01B10B58);
		}

		void Print(const char* a_fmt, ...)
		{
			std::va_list args;
			va_start(args, a_fmt);
			using Fn = void(__thiscall*)(ConsoleLog*, const char*, std::va_list);
			reinterpret_cast<Fn>(0x008486F0)(this, a_fmt, args);
			va_end(args);
		}
	};

	// BSTEventSink / BSTEventSource (verified size 0x30 in ScriptEventSourceHolder::ctor 0x00436B90 & 0x0073E790)
	enum class BSEventNotifyControl : std::uint32_t
	{
		kContinue = 0,
		kStop = 1
	};

	template <class EventT>
	class BSTEventSource;

	template <class EventT>
	class BSTEventSink
	{
	public:
		virtual ~BSTEventSink() = default;
		virtual BSEventNotifyControl ProcessEvent(const EventT* a_event, BSTEventSource<EventT>* a_source) = 0;
	};

	struct BSSpinLock
	{
		volatile std::uint32_t owningThread{ 0 };
		volatile std::uint32_t lockCount{ 0 };

		void Lock()
		{
			const std::uint32_t myThread = ::GetCurrentThreadId();
			if (owningThread == myThread) {
				++lockCount;
				return;
			}
			while (::InterlockedCompareExchange(reinterpret_cast<volatile LONG*>(&owningThread), static_cast<LONG>(myThread), 0) != 0) {
				::Sleep(0);
			}
			lockCount = 1;
		}

		void Unlock()
		{
			if (--lockCount == 0) {
				::InterlockedExchange(reinterpret_cast<volatile LONG*>(&owningThread), 0);
			}
		}
	};
	static_assert(sizeof(BSSpinLock) == 0x08);

	template <class EventT>
	class BSTEventSource
	{
	public:
		using Sink = BSTEventSink<EventT>;

		mutable BSSpinLock lock;               // +0x00
		BSTArray<Sink*>    sinks;              // +0x08
		BSTArray<Sink*>    pendingRegisters;   // +0x14
		BSTArray<Sink*>    pendingUnregisters; // +0x20
		bool               notifying;          // +0x2C
		std::uint8_t       pad2D[3];           // +0x2D

		void AddEventSink(Sink* a_sink)
		{
			if (!a_sink) {
				return;
			}
			lock.Lock();
			auto& target = notifying ? pendingRegisters : sinks;
			bool exists = false;
			for (auto* s : target) {
				if (s == a_sink) {
					exists = true;
					break;
				}
			}
			if (!exists) {
				target.push_back(a_sink);
			}
			lock.Unlock();
		}

		void PrependEventSink(Sink* a_sink)
		{
			if (!a_sink) {
				return;
			}
			lock.Lock();
			auto& target = notifying ? pendingRegisters : sinks;
			bool exists = false;
			for (auto* s : target) {
				if (s == a_sink) {
					exists = true;
					break;
				}
			}
			if (!exists) {
				target.push_back(a_sink);
				if (target.size() > 1) {
					for (std::uint32_t i = target.size() - 1; i > 0; --i) {
						target[i] = target[i - 1];
					}
					target[0] = a_sink;
				}
			}
			lock.Unlock();
		}
	};
	static_assert(sizeof(BSTEventSource<void>) == 0x30);

	// Event structs (32-bit Skyrim LE layouts)
	struct TESDeathEvent
	{
		NiPointer<TESObjectREFR> actorDying;  // +0x00
		NiPointer<TESObjectREFR> actorKiller; // +0x04
		bool                     dead;        // +0x08
		std::uint8_t             pad09[3];    // +0x09
	};
	static_assert(offsetof(TESDeathEvent, dead) == 0x08);
	static_assert(sizeof(TESDeathEvent) == 0x0C);

	struct TESFormDeleteEvent
	{
		FormID formID; // +0x00
	};
	static_assert(sizeof(TESFormDeleteEvent) == 0x04);

	struct MenuOpenCloseEvent
	{
		BSFixedString menuName; // +0x00
		bool          opening;  // +0x04
		std::uint8_t  pad05[3]; // +0x05
	};
	static_assert(offsetof(MenuOpenCloseEvent, opening) == 0x04);
	static_assert(sizeof(MenuOpenCloseEvent) == 0x08);

	// ScriptEventSourceHolder (direct instance at 0x012E4C30; verified in 0x00438740 / 0x00436B90)
	// TESDeathEvent source at +0x1E0, TESFormDeleteEvent source at +0x2A0
	class ScriptEventSourceHolder
	{
	public:
		[[nodiscard]] static ScriptEventSourceHolder* GetSingleton() noexcept
		{
			return reinterpret_cast<ScriptEventSourceHolder*>(0x012E4C30);
		}

		template <class EventT>
		[[nodiscard]] BSTEventSource<EventT>* GetEventSource() noexcept
		{
			if constexpr (std::is_same_v<EventT, TESDeathEvent>) {
				return reinterpret_cast<BSTEventSource<TESDeathEvent>*>(reinterpret_cast<std::uintptr_t>(this) + 0x1E0);
			} else if constexpr (std::is_same_v<EventT, TESFormDeleteEvent>) {
				return reinterpret_cast<BSTEventSource<TESFormDeleteEvent>*>(reinterpret_cast<std::uintptr_t>(this) + 0x2A0);
			} else {
				static_assert(!std::is_same_v<EventT, EventT>, "Unsupported ScriptEventSourceHolder event type");
			}
		}

		template <class EventT>
		void AddEventSink(BSTEventSink<EventT>* a_sink)
		{
			GetEventSource<EventT>()->AddEventSink(a_sink);
		}

		template <class EventT>
		void PrependEventSink(BSTEventSink<EventT>* a_sink)
		{
			GetEventSource<EventT>()->PrependEventSink(a_sink);
		}
	};

	// UI / MenuManager (singleton pointer 0x012E3548; MenuOpenCloseEvent source at +0x04)
	class UI
	{
	public:
		[[nodiscard]] static UI* GetSingleton() noexcept
		{
			return *reinterpret_cast<UI**>(0x012E3548);
		}

		[[nodiscard]] BSTEventSource<MenuOpenCloseEvent>* GetEventSource() noexcept
		{
			return reinterpret_cast<BSTEventSource<MenuOpenCloseEvent>*>(reinterpret_cast<std::uintptr_t>(this) + 0x04);
		}

		void AddEventSink(BSTEventSink<MenuOpenCloseEvent>* a_sink)
		{
			GetEventSource()->AddEventSink(a_sink);
		}
	};

	struct RaceSexMenu
	{
		static constexpr std::string_view MENU_NAME{ "RaceSex Menu" };
	};
}
