#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <optional>
#include <vector>

#include "TESForm_LE.h"

namespace RE
{
	class EnchantmentItem;
	class BGSEquipSlot;
	class TESObjectARMO;
	class SpellItem;
	class TESLevSpell;
	class TESShout;
	class TESBoundObject;
	class TESFaction;
	class TESLevItem;
	class BGSVoiceType;
	class BGSPerk;
	class TESPackage;
	class TESRace;
	class BGSListForm;
	class ExtraDataList;

	enum class SEX : std::uint32_t
	{
		kNone = static_cast<std::uint32_t>(-1),
		kMale = 0,
		kFemale = 1
	};

	// BGSKeyword (kTypeID = 4, size 0x18, vtable 0x010A3184)
	class BGSKeyword : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::Keyword;

		BSFixedString formEditorID;  // +0x14
	};
	static_assert(offsetof(BGSKeyword, formEditorID) == 0x14);
	static_assert(sizeof(BGSKeyword) == 0x18);
	template <> struct RTTITraits<BGSKeyword> { static constexpr std::uintptr_t id = RTTI::BGSKeyword; };

	// BGSKeywordForm (size 0x0C, vtable 0x0107C3D0)
	// Verified: Load (0x0044B490) & dtor (0x0044B3C0) allocate/free keywords via FormHeap (0x004017F0 / 0x004017D0)
	class BGSKeywordForm
	{
	public:
		void*         vtable;       // +0x00
		BGSKeyword**  keywords;     // +0x04
		std::uint32_t numKeywords;  // +0x08

		[[nodiscard]] bool HasKeyword(const BGSKeyword* a_keyword) const noexcept
		{
			if (!a_keyword || !keywords) {
				return false;
			}
			for (std::uint32_t i = 0; i < numKeywords; ++i) {
				if (keywords[i] == a_keyword) {
					return true;
				}
			}
			return false;
		}

		bool AddKeywords(const std::vector<BGSKeyword*>& a_keywords)
		{
			if (a_keywords.empty()) {
				return false;
			}
			std::vector<BGSKeyword*> toAdd;
			toAdd.reserve(a_keywords.size());
			for (auto* kw : a_keywords) {
				if (kw && !HasKeyword(kw)) {
					toAdd.push_back(kw);
				}
			}
			if (toAdd.empty()) {
				return false;
			}

			const std::uint32_t oldCount = numKeywords;
			const std::uint32_t newCount = oldCount + static_cast<std::uint32_t>(toAdd.size());
			auto* newBuf = static_cast<BGSKeyword**>(FormHeap_Allocate(sizeof(BGSKeyword*) * newCount));
			if (!newBuf) {
				return false;
			}

			if (oldCount > 0 && keywords) {
				std::memcpy(newBuf, keywords, sizeof(BGSKeyword*) * oldCount);
			}
			for (std::uint32_t i = 0; i < toAdd.size(); ++i) {
				newBuf[oldCount + i] = toAdd[i];
			}

			BGSKeyword** oldBuf = keywords;
			keywords = newBuf;
			numKeywords = newCount;
			if (oldBuf) {
				FormHeap_Free(oldBuf);
			}
			return true;
		}

		bool AddKeyword(BGSKeyword* a_keyword)
		{
			if (!a_keyword || HasKeyword(a_keyword)) {
				return false;
			}
			std::vector<BGSKeyword*> one{ a_keyword };
			return AddKeywords(one);
		}

		bool RemoveKeywords(const std::vector<BGSKeyword*>& a_keywords)
		{
			if (a_keywords.empty() || !keywords || numKeywords == 0) {
				return false;
			}
			std::vector<BGSKeyword*> kept;
			kept.reserve(numKeywords);
			bool removed = false;
			for (std::uint32_t i = 0; i < numKeywords; ++i) {
				if (std::find(a_keywords.begin(), a_keywords.end(), keywords[i]) != a_keywords.end()) {
					removed = true;
				} else {
					kept.push_back(keywords[i]);
				}
			}
			if (!removed) {
				return false;
			}
			BGSKeyword** oldBuf = keywords;
			if (kept.empty()) {
				keywords = nullptr;
				numKeywords = 0;
			} else {
				auto* newBuf = static_cast<BGSKeyword**>(FormHeap_Allocate(sizeof(BGSKeyword*) * kept.size()));
				if (!newBuf) {
					return false;
				}
				std::memcpy(newBuf, kept.data(), sizeof(BGSKeyword*) * kept.size());
				keywords = newBuf;
				numKeywords = static_cast<std::uint32_t>(kept.size());
			}
			if (oldBuf) {
				FormHeap_Free(oldBuf);
			}
			return true;
		}

		[[nodiscard]] std::uint32_t GetNumKeywords() const noexcept { return numKeywords; }

		template <class Fn>
		void ForEachKeyword(Fn&& a_fn) const
		{
			if (!keywords) {
				return;
			}
			for (std::uint32_t i = 0; i < numKeywords; ++i) {
				if (keywords[i]) {
					if (a_fn(keywords[i]) == BSContainer::ForEachResult::kStop) {
						return;
					}
				}
			}
		}
	};
	static_assert(offsetof(BGSKeywordForm, keywords) == 0x04);
	static_assert(offsetof(BGSKeywordForm, numKeywords) == 0x08);
	static_assert(sizeof(BGSKeywordForm) == 0x0C);
	template <> struct RTTITraits<BGSKeywordForm> { static constexpr std::uintptr_t id = RTTI::BGSKeywordForm; };

	// TESFullName (size 0x08)
	class TESFullName
	{
	public:
		void*         vtable;    // +0x00
		BSFixedString fullName;  // +0x04

		[[nodiscard]] const char* GetFullName() const noexcept { return fullName.c_str(); }
	};
	static_assert(offsetof(TESFullName, fullName) == 0x04);
	static_assert(sizeof(TESFullName) == 0x08);
	template <> struct RTTITraits<TESFullName> { static constexpr std::uintptr_t id = RTTI::TESFullName; };

	inline const char* TESForm::GetName() const
	{
		if (const auto* fullName = As<TESFullName>()) {
			return fullName->GetFullName();
		}
		return "";
	}

	// TESModel (size 0x14)
	class TESModel
	{
	public:
		void*         vtable;     // +0x00
		BSFixedString model;      // +0x04
		std::uint8_t  pad08[0xC]; // +0x08

		[[nodiscard]] const char* GetModel() const noexcept { return model.c_str(); }
	};
	static_assert(offsetof(TESModel, model) == 0x04);
	static_assert(sizeof(TESModel) == 0x14);
	template <> struct RTTITraits<TESModel> { static constexpr std::uintptr_t id = RTTI::TESModel; };

	// TESEnchantableForm (size 0x0C)
	class TESEnchantableForm
	{
	public:
		void*            vtable;              // +0x00
		EnchantmentItem* formEnchanting;      // +0x04
		std::uint16_t    amountofEnchantment; // +0x08
		std::uint16_t    pad0A;               // +0x0A
	};
	static_assert(offsetof(TESEnchantableForm, formEnchanting) == 0x04);
	static_assert(sizeof(TESEnchantableForm) == 0x0C);

	// TESWeightForm (size 0x08)
	class TESWeightForm
	{
	public:
		void* vtable;  // +0x00
		float weight;  // +0x04
	};
	static_assert(offsetof(TESWeightForm, weight) == 0x04);
	static_assert(sizeof(TESWeightForm) == 0x08);

	// TESAttackDamageForm (size 0x08)
	class TESAttackDamageForm
	{
	public:
		void*         vtable;        // +0x00
		std::uint16_t attackDamage;  // +0x04
		std::uint16_t pad06;         // +0x06

		[[nodiscard]] std::uint16_t GetAttackDamage() const noexcept { return attackDamage; }
	};
	static_assert(offsetof(TESAttackDamageForm, attackDamage) == 0x04);
	static_assert(sizeof(TESAttackDamageForm) == 0x08);

	// BGSEquipType (size 0x08)
	class BGSEquipType
	{
	public:
		void*         vtable;     // +0x00
		BGSEquipSlot* equipSlot;  // +0x04

		[[nodiscard]] BGSEquipSlot* GetEquipSlot() const noexcept { return equipSlot; }
	};
	static_assert(offsetof(BGSEquipType, equipSlot) == 0x04);
	static_assert(sizeof(BGSEquipType) == 0x08);
	template <> struct RTTITraits<BGSEquipType> { static constexpr std::uintptr_t id = RTTI::BGSEquipType; };

	namespace BIPED_MODEL
	{
		enum class BipedObjectSlot : std::uint32_t
		{
			kNone = 0
		};

		enum class ArmorType : std::uint32_t
		{
			kLightArmor = 0,
			kHeavyArmor = 1,
			kClothing = 2
		};
	}

	// BGSBipedObjectForm (size 0x0C)
	class BGSBipedObjectForm
	{
	public:
		void*                  vtable;            // +0x00
		std::uint32_t          bipedObjectSlots;  // +0x04
		BIPED_MODEL::ArmorType armorType;         // +0x08

		[[nodiscard]] BIPED_MODEL::ArmorType GetArmorType() const noexcept { return armorType; }
		[[nodiscard]] bool                   HasPartOf(BIPED_MODEL::BipedObjectSlot a_slot) const noexcept
		{
			return (bipedObjectSlots & static_cast<std::uint32_t>(a_slot)) != 0;
		}
	};
	static_assert(offsetof(BGSBipedObjectForm, bipedObjectSlots) == 0x04);
	static_assert(offsetof(BGSBipedObjectForm, armorType) == 0x08);
	static_assert(sizeof(BGSBipedObjectForm) == 0x0C);

	// BGSSkinForm (size 0x08)
	class BGSSkinForm
	{
	public:
		void*          vtable;  // +0x00
		TESObjectARMO* skin;    // +0x04
	};
	static_assert(offsetof(BGSSkinForm, skin) == 0x04);
	static_assert(sizeof(BGSSkinForm) == 0x08);

	// TESSpellList (size 0x08)
	// Verified in TESV.exe 1.9.32.0.8 (TESSpellList::InitItem 0x004575B0):
	//   SpellData & spells/levSpells/shouts arrays are FormHeap-owned (0x004017F0 / 0x004017D0).
	class TESSpellList
	{
	public:
		struct SpellData
		{
			SpellItem**   spells{ nullptr };       // +0x00
			TESLevSpell** levSpells{ nullptr };    // +0x04
			TESShout**    shouts{ nullptr };       // +0x08
			std::uint32_t numSpells{ 0 };          // +0x0C
			std::uint32_t numLevSpells{ 0 };       // +0x10
			std::uint32_t numShouts{ 0 };          // +0x14

			[[nodiscard]] std::optional<std::uint32_t> GetIndex(const SpellItem* a_spell) const noexcept
			{
				if (!a_spell || !spells) {
					return std::nullopt;
				}
				for (std::uint32_t i = 0; i < numSpells; ++i) {
					if (spells[i] == a_spell) {
						return i;
					}
				}
				return std::nullopt;
			}

			[[nodiscard]] std::optional<std::uint32_t> GetIndex(const TESLevSpell* a_spell) const noexcept
			{
				if (!a_spell || !levSpells) {
					return std::nullopt;
				}
				for (std::uint32_t i = 0; i < numLevSpells; ++i) {
					if (levSpells[i] == a_spell) {
						return i;
					}
				}
				return std::nullopt;
			}

			[[nodiscard]] std::optional<std::uint32_t> GetIndex(const TESShout* a_shout) const noexcept
			{
				if (!a_shout || !shouts) {
					return std::nullopt;
				}
				for (std::uint32_t i = 0; i < numShouts; ++i) {
					if (shouts[i] == a_shout) {
						return i;
					}
				}
				return std::nullopt;
			}

		private:
			template <class T>
			static bool AddArrayEntries(T**& a_arr, std::uint32_t& a_count, const std::vector<T*>& a_toAdd)
			{
				if (a_toAdd.empty()) {
					return false;
				}
				std::vector<T*> filtered;
				filtered.reserve(a_toAdd.size());
				for (auto* item : a_toAdd) {
					if (!item) {
						continue;
					}
					bool exists = false;
					if (a_arr) {
						for (std::uint32_t i = 0; i < a_count; ++i) {
							if (a_arr[i] == item) {
								exists = true;
								break;
							}
						}
					}
					if (!exists && std::find(filtered.begin(), filtered.end(), item) == filtered.end()) {
						filtered.push_back(item);
					}
				}
				if (filtered.empty()) {
					return false;
				}
				const std::uint32_t newCount = a_count + static_cast<std::uint32_t>(filtered.size());
				auto* newBuf = static_cast<T**>(FormHeap_Allocate(sizeof(T*) * newCount));
				if (!newBuf) {
					return false;
				}
				if (a_count > 0 && a_arr) {
					std::memcpy(newBuf, a_arr, sizeof(T*) * a_count);
				}
				for (std::uint32_t i = 0; i < filtered.size(); ++i) {
					newBuf[a_count + i] = filtered[i];
				}
				T** oldBuf = a_arr;
				a_arr = newBuf;
				a_count = newCount;
				if (oldBuf) {
					FormHeap_Free(oldBuf);
				}
				return true;
			}

			template <class T>
			static bool RemoveArrayEntries(T**& a_arr, std::uint32_t& a_count, const std::vector<T*>& a_toRemove)
			{
				if (a_toRemove.empty() || !a_arr || a_count == 0) {
					return false;
				}
				std::vector<T*> kept;
				kept.reserve(a_count);
				bool removed = false;
				for (std::uint32_t i = 0; i < a_count; ++i) {
					if (std::find(a_toRemove.begin(), a_toRemove.end(), a_arr[i]) != a_toRemove.end()) {
						removed = true;
					} else {
						kept.push_back(a_arr[i]);
					}
				}
				if (!removed) {
					return false;
				}
				T** oldBuf = a_arr;
				if (kept.empty()) {
					a_arr = nullptr;
					a_count = 0;
				} else {
					auto* newBuf = static_cast<T**>(FormHeap_Allocate(sizeof(T*) * kept.size()));
					if (!newBuf) {
						return false;
					}
					std::memcpy(newBuf, kept.data(), sizeof(T*) * kept.size());
					a_arr = newBuf;
					a_count = static_cast<std::uint32_t>(kept.size());
				}
				if (oldBuf) {
					FormHeap_Free(oldBuf);
				}
				return true;
			}

		public:
			bool AddSpells(const std::vector<SpellItem*>& a_spells) { return AddArrayEntries(spells, numSpells, a_spells); }
			bool AddLevSpells(const std::vector<TESLevSpell*>& a_spells) { return AddArrayEntries(levSpells, numLevSpells, a_spells); }
			bool AddShouts(const std::vector<TESShout*>& a_shouts) { return AddArrayEntries(shouts, numShouts, a_shouts); }

			bool RemoveSpells(const std::vector<SpellItem*>& a_spells) { return RemoveArrayEntries(spells, numSpells, a_spells); }
			bool RemoveLevSpells(const std::vector<TESLevSpell*>& a_spells) { return RemoveArrayEntries(levSpells, numLevSpells, a_spells); }
			bool RemoveShouts(const std::vector<TESShout*>& a_shouts) { return RemoveArrayEntries(shouts, numShouts, a_shouts); }
		};
		static_assert(sizeof(SpellData) == 0x18);

		void*      vtable;        // +0x00
		SpellData* actorEffects;  // +0x04

		SpellData* GetOrCreateSpellData()
		{
			if (!actorEffects) {
				actorEffects = static_cast<SpellData*>(FormHeap_Allocate(sizeof(SpellData)));
				if (actorEffects) {
					std::memset(actorEffects, 0, sizeof(SpellData));
				}
			}
			return actorEffects;
		}
	};
	static_assert(offsetof(TESSpellList, actorEffects) == 0x04);
	static_assert(sizeof(TESSpellList) == 0x08);
	template <> struct RTTITraits<TESSpellList> { static constexpr std::uintptr_t id = RTTI::TESSpellList; };

	// FACTION_RANK (size 0x08) & TESActorBaseData (size 0x38, at TESNPC +0x20)
	// Verified in TESV.exe 1.9.32.0.8 (TESActorBaseData::InitItem 0x0044DF50 & GetLevel 0x0044D4D0)
	struct FACTION_RANK
	{
		TESFaction*  faction;  // +0x00
		std::int8_t  rank;     // +0x04
		std::uint8_t pad05[3]; // +0x05
	};
	static_assert(sizeof(FACTION_RANK) == 0x08);

	struct ACTOR_BASE_DATA
	{
		std::uint32_t actorBaseFlags;    // +0x00 (+0x04): 0x01=Female, 0x20=Unique, 0x80=PCLevelMult, 0x4000=Summonable
		std::int16_t  magickaOffset;     // +0x04 (+0x08)
		std::int16_t  staminaOffset;     // +0x06 (+0x0A)
		std::uint16_t level;             // +0x08 (+0x0C)
		std::uint16_t calcLevelMin;      // +0x0A (+0x0E)
		std::uint16_t calcLevelMax;      // +0x0C (+0x10)
		std::uint16_t speedMult;         // +0x0E (+0x12)
		std::uint16_t baseDisposition;   // +0x10 (+0x14)
		std::uint16_t templateUseFlags;  // +0x12 (+0x16)
		std::int16_t  healthOffset;      // +0x14 (+0x18)
		std::int16_t  bleedoutOverride;  // +0x16 (+0x1A)
	};
	static_assert(sizeof(ACTOR_BASE_DATA) == 0x18);

	class TESActorBaseData
	{
	public:
		void*                  vtable;            // +0x00
		ACTOR_BASE_DATA        actorData;         // +0x04
		TESLevItem*            deathItem;         // +0x1C
		BGSVoiceType*          voiceType;         // +0x20
		TESForm*               baseTemplateForm;  // +0x24
		TESForm**              templateForms;     // +0x28
		BSTArray<FACTION_RANK> factions;          // +0x2C

		[[nodiscard]] std::uint16_t GetLevel() const
		{
			using Fn = std::uint16_t(__thiscall*)(const TESActorBaseData*);
			return reinterpret_cast<Fn>(0x0044D4D0)(this);
		}
		[[nodiscard]] bool IsFemale() const noexcept { return (actorData.actorBaseFlags & 0x0001u) != 0; }
		[[nodiscard]] SEX  GetSex() const noexcept { return IsFemale() ? SEX::kFemale : SEX::kMale; }
		[[nodiscard]] bool IsUnique() const noexcept { return (actorData.actorBaseFlags & 0x0020u) != 0; }
		[[nodiscard]] bool HasPCLevelMult() const noexcept { return (actorData.actorBaseFlags & 0x0080u) != 0; }
		[[nodiscard]] bool IsSummonable() const noexcept { return (actorData.actorBaseFlags & 0x4000u) != 0; }

		[[nodiscard]] bool IsInFaction(const TESFaction* a_faction) const noexcept
		{
			if (!a_faction) {
				return false;
			}
			for (const auto& fr : factions) {
				if (fr.faction == a_faction && fr.rank >= 0) {
					return true;
				}
			}
			return false;
		}
	};
	static_assert(offsetof(TESActorBaseData, actorData) == 0x04);
	static_assert(offsetof(TESActorBaseData, deathItem) == 0x1C);
	static_assert(offsetof(TESActorBaseData, voiceType) == 0x20);
	static_assert(offsetof(TESActorBaseData, baseTemplateForm) == 0x24);
	static_assert(offsetof(TESActorBaseData, factions) == 0x2C);
	static_assert(sizeof(TESActorBaseData) == 0x38);
	template <> struct RTTITraits<TESActorBaseData> { static constexpr std::uintptr_t id = RTTI::TESActorBaseData; };

	// TESContainer (size 0x0C, at TESNPC +0x58)
	// Verified in TESV.exe 1.9.32.0.8 (TESContainer::ClearData 0x0044F410): FormHeap-owned
	struct ContainerObject
	{
		std::int32_t    count;      // +0x00
		TESBoundObject* obj;        // +0x04
		ExtraDataList*  itemExtra;  // +0x08
	};
	static_assert(sizeof(ContainerObject) == 0x0C);

	class TESContainer
	{
	public:
		void*             vtable;               // +0x00
		ContainerObject** containerObjects;     // +0x04
		std::uint32_t     numContainerObjects;  // +0x08

		bool AddObjectsToContainer(const std::map<TESBoundObject*, std::int32_t>& a_objects, TESForm* /*a_owner*/ = nullptr)
		{
			if (a_objects.empty()) {
				return false;
			}
			std::vector<ContainerObject*> toAppend;
			toAppend.reserve(a_objects.size());
			bool changed = false;

			for (const auto& [obj, count] : a_objects) {
				if (!obj || count <= 0) {
					continue;
				}
				bool found = false;
				if (containerObjects) {
					for (std::uint32_t i = 0; i < numContainerObjects; ++i) {
						if (auto* entry = containerObjects[i]; entry && entry->obj == obj && !entry->itemExtra) {
							entry->count += count;
							found = true;
							changed = true;
							break;
						}
					}
				}
				if (!found) {
					auto* newEntry = static_cast<ContainerObject*>(FormHeap_Allocate(sizeof(ContainerObject)));
					if (newEntry) {
						newEntry->count = count;
						newEntry->obj = obj;
						newEntry->itemExtra = nullptr;
						toAppend.push_back(newEntry);
					}
				}
			}

			if (!toAppend.empty()) {
				const std::uint32_t oldCount = numContainerObjects;
				const std::uint32_t newCount = oldCount + static_cast<std::uint32_t>(toAppend.size());
				auto* newBuf = static_cast<ContainerObject**>(FormHeap_Allocate(sizeof(ContainerObject*) * newCount));
				if (!newBuf) {
					for (auto* e : toAppend) {
						FormHeap_Free(e);
					}
					return changed;
				}
				if (oldCount > 0 && containerObjects) {
					std::memcpy(newBuf, containerObjects, sizeof(ContainerObject*) * oldCount);
				}
				for (std::uint32_t i = 0; i < toAppend.size(); ++i) {
					newBuf[oldCount + i] = toAppend[i];
				}
				ContainerObject** oldBuf = containerObjects;
				containerObjects = newBuf;
				numContainerObjects = newCount;
				if (oldBuf) {
					FormHeap_Free(oldBuf);
				}
				changed = true;
			}
			return changed;
		}
	};
	static_assert(offsetof(TESContainer, containerObjects) == 0x04);
	static_assert(offsetof(TESContainer, numContainerObjects) == 0x08);
	static_assert(sizeof(TESContainer) == 0x0C);
	template <> struct RTTITraits<TESContainer> { static constexpr std::uintptr_t id = RTTI::TESContainer; };

	// TESAIForm (size 0x18, at TESNPC +0x6C)
	// Verified in TESV.exe 1.9.32.0.8 (TESAIForm::ClearData 0x0044E6A0 -> aiPackages at +0x10)
	struct PackageList
	{
		BSSimpleList<TESPackage*> packages; // +0x00
	};
	static_assert(sizeof(PackageList) == 0x08);

	class TESAIForm
	{
	public:
		void*        vtable;       // +0x00
		std::uint8_t pad04[0x0C];  // +0x04 (aiData)
		PackageList  aiPackages;   // +0x10
	};
	static_assert(offsetof(TESAIForm, aiPackages) == 0x10);
	static_assert(sizeof(TESAIForm) == 0x18);
	template <> struct RTTITraits<TESAIForm> { static constexpr std::uintptr_t id = RTTI::TESAIForm; };

	// BGSPerkRankArray (size 0x0C, at TESNPC +0xB4)
	// Verified in TESV.exe 1.9.32.0.8 (ForEach 0x0044C870, Clear 0x0044C910 -> FormHeap)
	struct PerkRankData
	{
		BGSPerk*     perk;        // +0x00
		std::int8_t  currentRank; // +0x04
		std::uint8_t pad05[3];    // +0x05
	};
	static_assert(sizeof(PerkRankData) == 0x08);

	class BGSPerkRankArray
	{
	public:
		void*         vtable;    // +0x00
		PerkRankData* perks;     // +0x04
		std::uint32_t perkCount; // +0x08

		[[nodiscard]] std::optional<std::uint32_t> GetPerkIndex(const BGSPerk* a_perk) const noexcept
		{
			if (!a_perk || !perks) {
				return std::nullopt;
			}
			for (std::uint32_t i = 0; i < perkCount; ++i) {
				if (perks[i].perk == a_perk) {
					return i;
				}
			}
			return std::nullopt;
		}

		bool AddPerks(const std::vector<BGSPerk*>& a_perks, std::int8_t a_rank = 1)
		{
			if (a_perks.empty()) {
				return false;
			}
			std::vector<BGSPerk*> toAdd;
			toAdd.reserve(a_perks.size());
			for (auto* p : a_perks) {
				if (p && !GetPerkIndex(p).has_value() && std::find(toAdd.begin(), toAdd.end(), p) == toAdd.end()) {
					toAdd.push_back(p);
				}
			}
			if (toAdd.empty()) {
				return false;
			}
			const std::uint32_t oldCount = perkCount;
			const std::uint32_t newCount = oldCount + static_cast<std::uint32_t>(toAdd.size());
			auto* newBuf = static_cast<PerkRankData*>(FormHeap_Allocate(sizeof(PerkRankData) * newCount));
			if (!newBuf) {
				return false;
			}
			if (oldCount > 0 && perks) {
				std::memcpy(newBuf, perks, sizeof(PerkRankData) * oldCount);
			}
			for (std::uint32_t i = 0; i < toAdd.size(); ++i) {
				newBuf[oldCount + i] = PerkRankData{ toAdd[i], a_rank, { 0, 0, 0 } };
			}
			PerkRankData* oldBuf = perks;
			perks = newBuf;
			perkCount = newCount;
			if (oldBuf) {
				FormHeap_Free(oldBuf);
			}
			return true;
		}

		bool RemovePerks(const std::vector<BGSPerk*>& a_perks)
		{
			if (a_perks.empty() || !perks || perkCount == 0) {
				return false;
			}
			std::vector<PerkRankData> kept;
			kept.reserve(perkCount);
			bool removed = false;
			for (std::uint32_t i = 0; i < perkCount; ++i) {
				if (std::find(a_perks.begin(), a_perks.end(), perks[i].perk) != a_perks.end()) {
					removed = true;
				} else {
					kept.push_back(perks[i]);
				}
			}
			if (!removed) {
				return false;
			}
			PerkRankData* oldBuf = perks;
			if (kept.empty()) {
				perks = nullptr;
				perkCount = 0;
			} else {
				auto* newBuf = static_cast<PerkRankData*>(FormHeap_Allocate(sizeof(PerkRankData) * kept.size()));
				if (!newBuf) {
					return false;
				}
				std::memcpy(newBuf, kept.data(), sizeof(PerkRankData) * kept.size());
				perks = newBuf;
				perkCount = static_cast<std::uint32_t>(kept.size());
			}
			if (oldBuf) {
				FormHeap_Free(oldBuf);
			}
			return true;
		}
	};
	static_assert(offsetof(BGSPerkRankArray, perks) == 0x04);
	static_assert(offsetof(BGSPerkRankArray, perkCount) == 0x08);
	static_assert(sizeof(BGSPerkRankArray) == 0x0C);
	template <> struct RTTITraits<BGSPerkRankArray> { static constexpr std::uintptr_t id = RTTI::BGSPerkRankArray; };

	// TESRaceForm (size 0x08, at TESNPC +0xC0)
	class TESRaceForm
	{
	public:
		void*    vtable; // +0x00
		TESRace* race;   // +0x04
	};
	static_assert(offsetof(TESRaceForm, race) == 0x04);
	static_assert(sizeof(TESRaceForm) == 0x08);
	template <> struct RTTITraits<TESRaceForm> { static constexpr std::uintptr_t id = RTTI::TESRaceForm; };

	// BGSOverridePackCollection (size 0x14, at TESNPC +0xC8)
	// Verified in TESV.exe 1.9.32.0.8 (ctor 0x0044C4D0)
	class BGSOverridePackCollection
	{
	public:
		void*        vtable;                        // +0x00
		BGSListForm* spectatorOverRidePackList;     // +0x04
		BGSListForm* observeCorpseOverRidePackList; // +0x08
		BGSListForm* guardWarnOverRidePackList;     // +0x0C
		BGSListForm* enterCombatOverRidePackList;   // +0x10
	};
	static_assert(offsetof(BGSOverridePackCollection, spectatorOverRidePackList) == 0x04);
	static_assert(offsetof(BGSOverridePackCollection, enterCombatOverRidePackList) == 0x10);
	static_assert(sizeof(BGSOverridePackCollection) == 0x14);
	template <> struct RTTITraits<BGSOverridePackCollection> { static constexpr std::uintptr_t id = RTTI::BGSOverridePackCollection; };

	// TESProduceForm (size 0x10)
	class TESProduceForm
	{
	public:
		void*           vtable;         // +0x00
		void*           harvestSound;   // +0x04
		TESBoundObject* produceItem;    // +0x08
		std::uint8_t    spring;         // +0x0C
		std::uint8_t    summer;         // +0x0D
		std::uint8_t    fall;           // +0x0E
		std::uint8_t    winter;         // +0x0F
	};
	static_assert(offsetof(TESProduceForm, produceItem) == 0x08);
	static_assert(sizeof(TESProduceForm) == 0x10);

	// BGSListForm (kTypeID = 91, size 0x28, vtable 0x0108D12C)
	// Verified in BGSListForm::ClearData (0x004FB6A0)
	class BGSListForm : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::FormList;

		BSTArray<TESForm*> forms;                 // +0x14
		BSTArray<FormID>*  scriptAddedTempForms;  // +0x20
		std::uint32_t      scriptAddedFormCount;  // +0x24

		template <class Fn>
		void ForEachForm(Fn&& a_fn) const
		{
			for (std::uint32_t i = 0; i < forms.size(); ++i) {
				if (auto* f = forms[i]) {
					if (a_fn(f) == BSContainer::ForEachResult::kStop) {
						return;
					}
				}
			}
			if (scriptAddedTempForms) {
				for (std::uint32_t i = 0; i < scriptAddedTempForms->size(); ++i) {
					if (auto* f = TESForm::LookupByID((*scriptAddedTempForms)[i])) {
						if (a_fn(f) == BSContainer::ForEachResult::kStop) {
							return;
						}
					}
				}
			}
		}
	};
	static_assert(offsetof(BGSListForm, forms) == 0x14);
	static_assert(offsetof(BGSListForm, scriptAddedTempForms) == 0x20);
	static_assert(sizeof(BGSListForm) == 0x28);
	template <> struct RTTITraits<BGSListForm> { static constexpr std::uintptr_t id = RTTI::BGSListForm; };
}
