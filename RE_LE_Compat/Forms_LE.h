#pragma once

#include <cstddef>
#include <cstdint>

#include "FormComponents_LE.h"

namespace RE
{
	enum class ActorValue : std::int32_t
	{
		kNone = -1,
		kAggression = 0,
		kConfidence = 1,
		kEnergy = 2,
		kMorality = 3,
		kMood = 4,
		kAssistance = 5,
		kOneHanded = 6,
		kTwoHanded = 7,
		kArchery = 8,
		kBlock = 9,
		kSmithing = 10,
		kHeavyArmor = 11,
		kLightArmor = 12,
		kPickpocket = 13,
		kLockpicking = 14,
		kSneak = 15,
		kAlchemy = 16,
		kSpeech = 17,
		kAlteration = 18,
		kConjuration = 19,
		kDestruction = 20,
		kIllusion = 21,
		kRestoration = 22,
		kEnchanting = 23,
		kHealth = 24,
		kMagicka = 25,
		kStamina = 26,
		kHealRate = 27,
		kMagickaRate = 28,
		kStaminaRate = 29,
		kSpeedMult = 30,
		kInventoryWeight = 31,
		kCarryWeight = 32,
		kCriticalChance = 33,
		kMeleeDamage = 34,
		kUnarmedDamage = 35,
		kMass = 36,
		kVoicePoints = 37,
		kVoiceRate = 38,
		kDamageResist = 39,
		kPoisonResist = 40,
		kResistFire = 41,
		kResistShock = 42,
		kResistFrost = 43,
		kResistMagic = 44,
		kResistDisease = 45,
		kPerceptionCondition = 46,
		kEnduranceCondition = 47,
		kLeftAttackCondition = 48,
		kRightAttackCondition = 49,
		kLeftMobilityCondition = 50,
		kRightMobilityCondition = 51,
		kBrainCondition = 52,
		kParalysis = 53,
		kInvisibility = 54,
		kNightEye = 55,
		kDetectLifeRange = 56,
		kWaterBreathing = 57,
		kWaterWalking = 58,
		kIgnoreCrippledLimbs = 59,
		kFame = 60,
		kInfamy = 61,
		kJumpingBonus = 62,
		kWardPower = 63,
		kRightItemCharge = 64,
		kArmorPerks = 65,
		kShieldPerks = 66,
		kWardDeflection = 67,
		kVariable01 = 68,
		kVariable02 = 69,
		kVariable03 = 70,
		kVariable04 = 71,
		kVariable05 = 72,
		kVariable06 = 73,
		kVariable07 = 74,
		kVariable08 = 75,
		kVariable09 = 76,
		kVariable10 = 77,
		kBowSpeedBonus = 78,
		kFavorActive = 79,
		kFavorsPerDay = 80,
		kFavorsPerDayTimer = 81,
		kLeftItemCharge = 82,
		kAbsorbChance = 83,
		kBlindness = 84,
		kWeaponSpeedMult = 85,
		kShoutRecoveryMult = 86,
		kBowStaggerBonus = 87,
		kTelekinesis = 88,
		kFavorPointsBonus = 89,
		kLastBribedIntimidated = 90,
		kLastFlattered = 91,
		kMovementNoiseMult = 92,
		kBypassVendorStolenCheck = 93,
		kBypassVendorKeywordCheck = 94,
		kWaitingForPlayer = 95,
		kOneHandedModifier = 96,
		kTwoHandedModifier = 97,
		kMarksmanModifier = 98,
		kBlockModifier = 99,
		kSmithingModifier = 100,
		kHeavyArmorModifier = 101,
		kLightArmorModifier = 102,
		kPickpocketModifier = 103,
		kLockpickingModifier = 104,
		kSneakingModifier = 105,
		kAlchemyModifier = 106,
		kSpeechcraftModifier = 107,
		kAlterationModifier = 108,
		kConjurationModifier = 109,
		kDestructionModifier = 110,
		kIllusionModifier = 111,
		kRestorationModifier = 112,
		kEnchantingModifier = 113,
		kOneHandedSkillAdvance = 114,
		kTwoHandedSkillAdvance = 115,
		kMarksmanSkillAdvance = 116,
		kBlockSkillAdvance = 117,
		kSmithingSkillAdvance = 118,
		kHeavyArmorSkillAdvance = 119,
		kLightArmorSkillAdvance = 120,
		kPickpocketSkillAdvance = 121,
		kLockpickingSkillAdvance = 122,
		kSneakingSkillAdvance = 123,
		kAlchemySkillAdvance = 124,
		kSpeechcraftSkillAdvance = 125,
		kAlterationSkillAdvance = 126,
		kConjurationSkillAdvance = 127,
		kDestructionSkillAdvance = 128,
		kIllusionSkillAdvance = 129,
		kRestorationSkillAdvance = 130,
		kEnchantingSkillAdvance = 131,
		kLeftWeaponSpeedMultiply = 132,
		kDragonSouls = 133,
		kCombatHealthRegenMultiply = 134,
		kOneHandedPowerModifier = 135,
		kTwoHandedPowerModifier = 136,
		kMarksmanPowerModifier = 137,
		kBlockPowerModifier = 138,
		kSmithingPowerModifier = 139,
		kHeavyArmorPowerModifier = 140,
		kLightArmorPowerModifier = 141,
		kPickpocketPowerModifier = 142,
		kLockpickingPowerModifier = 143,
		kSneakingPowerModifier = 144,
		kAlchemyPowerModifier = 145,
		kSpeechcraftPowerModifier = 146,
		kAlterationPowerModifier = 147,
		kConjurationPowerModifier = 148,
		kDestructionPowerModifier = 149,
		kIllusionPowerModifier = 150,
		kRestorationPowerModifier = 151,
		kEnchantingPowerModifier = 152,
		kDragonRend = 153,
		kAttackDamageMult = 154,
		kHealRateMult = 155,
		kMagickaRateMult = 156,
		kStaminaRateMult = 157,
		kWerewolfPerks = 158,
		kVampirePerks = 159,
		kGrabActorOffset = 160,
		kGrabbed = 161,
		kDEPRECATED05 = 162,
		kReflectDamage = 163
	};

	enum class EffectArchetype : std::int32_t
	{
		kNone = -1,
		kValueModifier = 0,
		kScript = 1,
		kDispel = 2,
		kCureDisease = 3,
		kAbsorb = 4,
		kDualValueModifier = 5,
		kCalm = 6,
		kDemoralize = 7,
		kFrenzy = 8,
		kDisarm = 9,
		kCommandSummoned = 10,
		kInvisibility = 11,
		kLight = 12,
		kDarkness = 13,
		kNightEye = 14,
		kLock = 15,
		kOpen = 16,
		kBoundWeapon = 17,
		kSummonCreature = 18,
		kDetectLife = 19,
		kTelekinesis = 20,
		kParalysis = 21,
		kReanimate = 22,
		kSoulTrap = 23,
		kTurnUndead = 24,
		kGuide = 25,
		kWerewolfFeed = 26,
		kCureParalysis = 27,
		kCureAddiction = 28,
		kCurePoison = 29,
		kConcussion = 30,
		kValueAndParts = 31,
		kAccumulateMagnitude = 32,
		kStagger = 33,
		kPeakValueModifier = 34,
		kCloak = 35,
		kWerewolf = 36,
		kSlowTime = 37,
		kRally = 38,
		kEnhanceWeapon = 39,
		kSpawnHazard = 40,
		kEtherealize = 41,
		kBanish = 42,
		kSpawnScriptedRef = 43,
		kDisguise = 44,
		kGrabActor = 45,
		kVampireLord = 46
	};

	namespace MagicSystem
	{
		enum class SpellType : std::uint32_t
		{
			kSpell = 0,
			kDisease = 1,
			kPower = 2,
			kLesserPower = 3,
			kAbility = 4,
			kPoison = 5,
			kEnchantment = 6,
			kPotion = 7,
			kIngredient = 8,
			kLeveledSpell = 9,
			kAddiction = 10,
			kVoicePower = 11,
			kStaffEnchantment = 12,
			kScroll = 13
		};

		enum class CastingType : std::uint32_t
		{
			kConstantEffect = 0,
			kFireAndForget = 1,
			kConcentration = 2
		};

		enum class Delivery : std::uint32_t
		{
			kSelf = 0,
			kTouch = 1,
			kAimed = 2,
			kTargetActor = 3,
			kTargetLocation = 4
		};
	}

	enum class SOUL_LEVEL : std::uint8_t
	{
		kNone = 0,
		kPetty = 1,
		kLesser = 2,
		kCommon = 3,
		kGreater = 4,
		kGrand = 5
	};

	enum class WEAPON_TYPE : std::uint8_t
	{
		kHandToHandMelee = 0,
		kOneHandSword = 1,
		kOneHandDagger = 2,
		kOneHandAxe = 3,
		kOneHandMace = 4,
		kTwoHandSword = 5,
		kTwoHandAxe = 6,
		kBow = 7,
		kStaff = 8,
		kCrossbow = 9
	};

	// Forward declarations for filter-target forms
	class BGSProjectile : public TESForm { public: static constexpr auto FORMTYPE = FormType::Projectile; };
	class TESEffectShader : public TESForm { public: static constexpr auto FORMTYPE = FormType::EffectShader; };
	class BGSReferenceEffect : public TESForm { public: static constexpr auto FORMTYPE = FormType::ReferenceEffect; };
	class BGSArtObject : public TESForm { public: static constexpr auto FORMTYPE = FormType::ArtObject; };
	class BGSMusicType : public TESForm { public: static constexpr auto FORMTYPE = FormType::MusicType; };
	class TESFaction : public TESForm { public: static constexpr auto FORMTYPE = FormType::Faction; };
	class BGSEquipSlot : public TESForm { public: static constexpr auto FORMTYPE = FormType::EquipSlot; };
	class BGSVoiceType : public TESForm { public: static constexpr auto FORMTYPE = FormType::VoiceType; };
	class TESLevItem;
	class TESObjectARMA;
	class TESWaterForm : public TESForm { public: static constexpr auto FORMTYPE = FormType::Water; };
	class BGSPerk : public TESForm { public: static constexpr auto FORMTYPE = FormType::Perk; };
	class TESBoundObject : public TESForm {};

	struct CALCED_OBJECT
	{
		TESForm*       form;          // +0x00
		std::uint16_t  count;         // +0x04
		std::uint16_t  unk06;         // +0x06
		std::uint8_t   pad08[0x0C];   // +0x08 (containerItemExtra / condition)
	};
	static_assert(sizeof(CALCED_OBJECT) == 0x14);

	// TESLevItem (kTypeID = 53, vtable 0x01083504; TESLeveledList subobject at +0x20)
	// Verified in TESV.exe 1.9.32.0.8 (sub_4834A0 -> lea ecx, [ebp+20h]; call 0x00453640)
	class TESLevItem : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::LeveledItem;

		void CalculateCurrentFormList(std::uint16_t a_level, std::int16_t a_count, BSScrapArray<CALCED_OBJECT>& a_calcedObjects, std::uint32_t a_arg4, bool a_useChanceNone)
		{
			auto* levList = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(this) + 0x20);
			using Fn = void(__thiscall*)(void*, std::uint16_t, std::int16_t, BSScrapArray<CALCED_OBJECT>*, std::uint32_t, bool);
			reinterpret_cast<Fn>(0x00453640)(levList, a_level, a_count, &a_calcedObjects, a_arg4, a_useChanceNone);
		}
	};

	template <> struct RTTITraits<TESBoundObject> { static constexpr std::uintptr_t id = RTTI::TESBoundObject; };

	template <> struct RTTITraits<BGSProjectile> { static constexpr std::uintptr_t id = RTTI::BGSProjectile; };
	template <> struct RTTITraits<TESEffectShader> { static constexpr std::uintptr_t id = RTTI::TESEffectShader; };
	template <> struct RTTITraits<BGSReferenceEffect> { static constexpr std::uintptr_t id = RTTI::BGSReferenceEffect; };
	template <> struct RTTITraits<BGSArtObject> { static constexpr std::uintptr_t id = RTTI::BGSArtObject; };
	template <> struct RTTITraits<BGSMusicType> { static constexpr std::uintptr_t id = RTTI::BGSMusicType; };
	template <> struct RTTITraits<TESFaction> { static constexpr std::uintptr_t id = RTTI::TESFaction; };
	template <> struct RTTITraits<BGSEquipSlot> { static constexpr std::uintptr_t id = RTTI::BGSEquipSlot; };
	template <> struct RTTITraits<BGSVoiceType> { static constexpr std::uintptr_t id = RTTI::BGSVoiceType; };
	template <> struct RTTITraits<TESLevItem> { static constexpr std::uintptr_t id = RTTI::TESLevItem; };
	template <> struct RTTITraits<TESWaterForm> { static constexpr std::uintptr_t id = RTTI::TESWaterForm; };
	template <> struct RTTITraits<BGSPerk> { static constexpr std::uintptr_t id = RTTI::BGSPerk; };

	// =========================================================================
	// 1. EffectSetting (kTypeID = 18, vtable 0x010776AC)
	// =========================================================================
	class EffectSetting : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::MagicEffect;

		struct EffectSettingData
		{
			enum class Flag : std::uint32_t
			{
				kHostile = 1u << 0,
				kDispelWithKeywords = 1u << 8
			};

			REX::EnumSet<Flag, std::uint32_t> flags;             // +0x00 (+0x38)
			float                             baseCost;          // +0x04 (+0x3C)
			TESForm*                          associatedForm;    // +0x08 (+0x40)
			ActorValue                        associatedSkill;   // +0x0C (+0x44)
			ActorValue                        resistVariable;    // +0x10 (+0x48)
			std::uint32_t                     pad14;             // +0x14 (+0x4C)
			void*                             light;             // +0x18 (+0x50)
			float                             taperWeight;       // +0x1C (+0x54)
			TESEffectShader*                  effectShader;      // +0x20 (+0x58)
			TESEffectShader*                  enchantShader;     // +0x24 (+0x5C)
			std::int32_t                      minimumSkill;      // +0x28 (+0x60)
			std::uint32_t                     spellmakingArea;   // +0x2C (+0x64)
			float                             spellmakingCharge; // +0x30 (+0x68)
			float                             taperCurve;        // +0x34 (+0x6C)
			float                             taperDuration;     // +0x38 (+0x70)
			float                             secondAVWeight;    // +0x3C (+0x74)
			EffectArchetype                   archetype;         // +0x40 (+0x78)
			ActorValue                        primaryAV;         // +0x44 (+0x7C)
			BGSProjectile*                    projectileBase;    // +0x48 (+0x80)
			void*                             explosion;         // +0x4C (+0x84)
			MagicSystem::CastingType          castingType;       // +0x50 (+0x88)
			MagicSystem::Delivery             delivery;          // +0x54 (+0x8C)
			ActorValue                        secondaryAV;       // +0x58 (+0x90)
			BGSArtObject*                     castingArt;        // +0x5C (+0x94)
			BGSArtObject*                     hitEffectArt;      // +0x60 (+0x98)
			void*                             impactDataSet;     // +0x64 (+0x9C)
			float                             skillUsageMult;    // +0x68 (+0xA0)
			void*                             dualCastData;      // +0x6C (+0xA4)
			float                             dualCastScale;     // +0x70 (+0xA8)
			BGSArtObject*                     enchantEffectArt;  // +0x74 (+0xAC)
			BGSReferenceEffect*               hitVisuals;        // +0x78 (+0xB0)
			BGSReferenceEffect*               enchantVisuals;    // +0x7C (+0xB4)
			void*                             equipAbility;      // +0x80 (+0xB8)
			void*                             imageSpaceMod;     // +0x84 (+0xBC)
			BGSPerk*                          perk;              // +0x88 (+0xC0)
			std::uint32_t                     soundVolume;       // +0x8C (+0xC4)
			float                             aiScore;           // +0x90 (+0xC8)
			float                             delayTime;         // +0x94 (+0xCC)
		};

		TESFullName       fullName;    // +0x14
		std::uint8_t      pad1C[0x08]; // +0x1C (BGSMenuDisplayObject)
		BGSKeywordForm    keywordForm; // +0x24
		std::uint8_t      pad30[0x08]; // +0x30
		EffectSettingData data;        // +0x38

		[[nodiscard]] bool        HasKeyword(const BGSKeyword* a_kw) const noexcept { return keywordForm.HasKeyword(a_kw); }
		bool                      AddKeywords(const std::vector<BGSKeyword*>& a_kws) { return keywordForm.AddKeywords(a_kws); }
		[[nodiscard]] bool        IsHostile() const noexcept { return data.flags.all(EffectSettingData::Flag::kHostile); }
		[[nodiscard]] ActorValue  GetMagickSkill() const noexcept { return data.associatedSkill; }
		[[nodiscard]] std::int32_t GetMinimumSkillLevel() const noexcept { return data.minimumSkill; }
	};
	static_assert(offsetof(EffectSetting, keywordForm) == 0x24);
	static_assert(offsetof(EffectSetting, data) == 0x38);
	static_assert(offsetof(EffectSetting, data) + offsetof(EffectSetting::EffectSettingData, associatedSkill) == 0x44);
	static_assert(offsetof(EffectSetting, data) + offsetof(EffectSetting::EffectSettingData, resistVariable) == 0x48);
	static_assert(offsetof(EffectSetting, data) + offsetof(EffectSetting::EffectSettingData, effectShader) == 0x58);
	static_assert(offsetof(EffectSetting, data) + offsetof(EffectSetting::EffectSettingData, minimumSkill) == 0x60);
	static_assert(offsetof(EffectSetting, data) + offsetof(EffectSetting::EffectSettingData, archetype) == 0x78);
	static_assert(offsetof(EffectSetting, data) + offsetof(EffectSetting::EffectSettingData, projectileBase) == 0x80);
	static_assert(offsetof(EffectSetting, data) + offsetof(EffectSetting::EffectSettingData, castingType) == 0x88);
	static_assert(offsetof(EffectSetting, data) + offsetof(EffectSetting::EffectSettingData, delivery) == 0x8C);
	static_assert(offsetof(EffectSetting, data) + offsetof(EffectSetting::EffectSettingData, castingArt) == 0x94);
	static_assert(offsetof(EffectSetting, data) + offsetof(EffectSetting::EffectSettingData, enchantEffectArt) == 0xAC);
	static_assert(offsetof(EffectSetting, data) + offsetof(EffectSetting::EffectSettingData, hitVisuals) == 0xB0);
	static_assert(offsetof(EffectSetting, data) + offsetof(EffectSetting::EffectSettingData, enchantVisuals) == 0xB4);
	static_assert(offsetof(EffectSetting, data) + offsetof(EffectSetting::EffectSettingData, perk) == 0xC0);
	template <> struct RTTITraits<EffectSetting> { static constexpr std::uintptr_t id = RTTI::EffectSetting; };

	// =========================================================================
	// 2. Effect & MagicItem (vtable 0x01077E7C)
	// =========================================================================
	struct Effect
	{
		std::uint8_t   pad00[0x0C]; // +0x00 (magnitude, area, duration)
		EffectSetting* baseEffect;  // +0x0C (verified in Effect::IsHostile 0x00402F90)
	};
	static_assert(offsetof(Effect, baseEffect) == 0x0C);

	class MagicItem : public TESForm
	{
	public:
		std::uint8_t     pad14[0x0C];  // +0x14 (TESBoundObject)
		TESFullName      fullName;     // +0x20
		BGSKeywordForm   keywordForm;  // +0x28
		BSTArray<Effect*> effects;     // +0x34
		std::int32_t     hostileCount; // +0x40
		EffectSetting*   avEffectSetting; // +0x44
		std::uint32_t    preloadCount; // +0x48
		void*            preloadedItem; // +0x4C

		bool AddKeywords(const std::vector<BGSKeyword*>& a_kws) { return keywordForm.AddKeywords(a_kws); }

		[[nodiscard]] Effect* GetCostliestEffectItem(std::int32_t a_arg1 = 5, bool a_arg2 = false) const
		{
			using Fn = Effect*(__thiscall*)(const MagicItem*, std::int32_t, bool);
			return reinterpret_cast<Fn>(0x00407860)(this, a_arg1, a_arg2);
		}

		[[nodiscard]] bool IsHostile() const noexcept { return hostileCount > 0; }

		// Verified virtual slots on MagicItem (0x01077E7C)
		[[nodiscard]] MagicSystem::SpellType GetSpellType() const
		{
			const auto fn = reinterpret_cast<MagicSystem::SpellType(__thiscall*)(const MagicItem*)>(
				(*reinterpret_cast<std::uintptr_t* const*>(this))[0x54]);
			return fn(this);
		}
		[[nodiscard]] MagicSystem::CastingType GetCastingType() const
		{
			const auto fn = reinterpret_cast<MagicSystem::CastingType(__thiscall*)(const MagicItem*)>(
				(*reinterpret_cast<std::uintptr_t* const*>(this))[0x56]);
			return fn(this);
		}
		[[nodiscard]] MagicSystem::Delivery GetDelivery() const
		{
			const auto fn = reinterpret_cast<MagicSystem::Delivery(__thiscall*)(const MagicItem*)>(
				(*reinterpret_cast<std::uintptr_t* const*>(this))[0x58]);
			return fn(this);
		}
		[[nodiscard]] bool IsFood() const
		{
			const auto fn = reinterpret_cast<bool(__thiscall*)(const MagicItem*)>(
				(*reinterpret_cast<std::uintptr_t* const*>(this))[0x5E]);
			return fn(this);
		}
		[[nodiscard]] bool IsPoison() const
		{
			const auto fn = reinterpret_cast<bool(__thiscall*)(const MagicItem*)>(
				(*reinterpret_cast<std::uintptr_t* const*>(this))[0x63]);
			return fn(this);
		}
	};
	static_assert(offsetof(MagicItem, keywordForm) == 0x28);
	static_assert(offsetof(MagicItem, effects) == 0x34);
	static_assert(offsetof(MagicItem, hostileCount) == 0x40);
	static_assert(sizeof(MagicItem) == 0x50);
	template <> struct RTTITraits<MagicItem> { static constexpr std::uintptr_t id = RTTI::MagicItem; };

	// =========================================================================
	// 3. SpellItem (kTypeID = 22, vtable 0x01078D84) & ScrollItem (kTypeID = 23)
	// =========================================================================
	class SpellItem : public MagicItem
	{
	public:
		static constexpr auto FORMTYPE = FormType::Spell;

		struct Data
		{
			std::int32_t             costOverride; // +0x00 (+0x6C)
			std::uint32_t            flags;        // +0x04 (+0x70)
			MagicSystem::SpellType   spellType;    // +0x08 (+0x74)
			float                    chargeTime;   // +0x0C (+0x78)
			MagicSystem::CastingType castingType;  // +0x10 (+0x7C)
			MagicSystem::Delivery    delivery;     // +0x14 (+0x80)
			float                    castDuration; // +0x18 (+0x84)
			float                    range;        // +0x1C (+0x88)
			BGSPerk*                 castingPerk;  // +0x20 (+0x8C)
		};

		BGSEquipType equipType;   // +0x50
		std::uint8_t pad58[0x14]; // +0x58
		Data         data;        // +0x6C
	};
	static_assert(offsetof(SpellItem, equipType) == 0x50);
	static_assert(offsetof(SpellItem, data) == 0x6C);
	static_assert(offsetof(SpellItem, data) + offsetof(SpellItem::Data, castingPerk) == 0x8C);
	template <> struct RTTITraits<SpellItem> { static constexpr std::uintptr_t id = RTTI::SpellItem; };

	class ScrollItem : public SpellItem
	{
	public:
		static constexpr auto FORMTYPE = FormType::Scroll;
	};
	template <> struct RTTITraits<ScrollItem> { static constexpr std::uintptr_t id = RTTI::ScrollItem; };

	// =========================================================================
	// 4. EnchantmentItem (kTypeID = 21, vtable 0x01077804)
	// =========================================================================
	class EnchantmentItem : public MagicItem
	{
	public:
		static constexpr auto FORMTYPE = FormType::Enchantment;

		struct Data
		{
			std::int32_t             costOverride;     // +0x00 (+0x50)
			std::uint32_t            flags;            // +0x04 (+0x54)
			MagicSystem::CastingType castingType;      // +0x08 (+0x58)
			std::int32_t             chargeOverride;   // +0x0C (+0x5C)
			MagicSystem::Delivery    delivery;         // +0x10 (+0x60)
			MagicSystem::SpellType   spellType;        // +0x14 (+0x64)
			float                    chargeTime;       // +0x18 (+0x68)
			EnchantmentItem*         baseEnchantment;  // +0x1C (+0x6C)
			BGSListForm*             wornRestrictions; // +0x20 (+0x70)
		};

		Data data; // +0x50
	};
	static_assert(offsetof(EnchantmentItem, data) == 0x50);
	static_assert(offsetof(EnchantmentItem, data) + offsetof(EnchantmentItem::Data, baseEnchantment) == 0x6C);
	static_assert(offsetof(EnchantmentItem, data) + offsetof(EnchantmentItem::Data, wornRestrictions) == 0x70);
	template <> struct RTTITraits<EnchantmentItem> { static constexpr std::uintptr_t id = RTTI::EnchantmentItem; };

	// =========================================================================
	// 5. AlchemyItem (kTypeID = 46, vtable 0x01076C1C) & IngredientItem (kTypeID = 30)
	// =========================================================================
	class AlchemyItem : public MagicItem
	{
	public:
		static constexpr auto FORMTYPE = FormType::AlchemyItem;
	};
	template <> struct RTTITraits<AlchemyItem> { static constexpr std::uintptr_t id = RTTI::AlchemyItem; };

	class IngredientItem : public MagicItem
	{
	public:
		static constexpr auto FORMTYPE = FormType::Ingredient;
	};
	template <> struct RTTITraits<IngredientItem> { static constexpr std::uintptr_t id = RTTI::IngredientItem; };

	// =========================================================================
	// 6. TESObjectARMO (kTypeID = 26, vtable 0x010847EC)
	// =========================================================================
	class TESObjectARMO : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::Armor;

		std::uint8_t       pad14[0x0C];       // +0x14
		TESFullName        fullName;          // +0x20
		std::uint8_t       pad28[0x08];       // +0x28
		TESEnchantableForm enchantable;       // +0x30 (formEnchanting +0x34)
		std::uint8_t       pad3C[0x08];       // +0x3C
		TESWeightForm      weightForm;        // +0x44 (weight +0x48)
		std::uint8_t       pad4C[0x8C];       // +0x4C
		BGSEquipType       equipType;         // +0xD8
		BGSBipedObjectForm bipedModel;        // +0xE0
		std::uint8_t       padEC[0x0C];       // +0xEC
		BGSKeywordForm     keywordForm;       // +0xF8
		std::uint8_t       pad104[0x0C];      // +0x104
		std::uint32_t            armorRating;   // +0x110 (DNAM)
		BSTArray<TESObjectARMA*> armorAddons;   // +0x114 (verified in TESObjectARMO::InitItem 0x004A2C80)
		TESObjectARMO*           templateArmor; // +0x120 (TNAM)

		[[nodiscard]] EnchantmentItem*       GetFormEnchanting() const noexcept { return enchantable.formEnchanting; }
		[[nodiscard]] BIPED_MODEL::ArmorType GetArmorType() const noexcept { return bipedModel.GetArmorType(); }
		[[nodiscard]] bool                   HasPartOf(BIPED_MODEL::BipedObjectSlot a_slot) const noexcept { return bipedModel.HasPartOf(a_slot); }
		[[nodiscard]] float                  GetWeight() const noexcept { return weightForm.weight; }
		[[nodiscard]] float                  GetArmorRating() const noexcept { return static_cast<float>(armorRating) / 100.0f; }
		bool                                 AddKeywords(const std::vector<BGSKeyword*>& a_kws) { return keywordForm.AddKeywords(a_kws); }
	};
	static_assert(offsetof(TESObjectARMO, enchantable) == 0x30);
	static_assert(offsetof(TESObjectARMO, weightForm) == 0x44);
	static_assert(offsetof(TESObjectARMO, equipType) == 0xD8);
	static_assert(offsetof(TESObjectARMO, bipedModel) == 0xE0);
	static_assert(offsetof(TESObjectARMO, keywordForm) == 0xF8);
	static_assert(offsetof(TESObjectARMO, armorRating) == 0x110);
	static_assert(offsetof(TESObjectARMO, templateArmor) == 0x120);
	template <> struct RTTITraits<TESObjectARMO> { static constexpr std::uintptr_t id = RTTI::TESObjectARMO; };

	// =========================================================================
	// 7. TESObjectWEAP (kTypeID = 41, vtable 0x01085C44)
	// =========================================================================
	class TESObjectWEAP : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::Weapon;

		struct WeaponData
		{
			std::uint8_t                      pad00[0x24];   // +0x00 (+0xC0)
			REX::Enum<ActorValue, std::int32_t> skill;       // +0x24 (+0xE4)
			std::uint8_t                      pad28[0x09];   // +0x28 (+0xE8)
			WEAPON_TYPE                       animationType; // +0x31 (+0xF1)
			std::uint8_t                      pad32[0x02];   // +0x32 (+0xF2)
		};

		std::uint8_t        pad14[0x0C];       // +0x14
		TESFullName         fullName;          // +0x20
		std::uint8_t        pad28[0x24];       // +0x28
		TESEnchantableForm  enchantable;       // +0x4C (formEnchanting +0x50)
		std::uint8_t        pad58[0x08];       // +0x58
		TESWeightForm       weightForm;        // +0x60 (weight +0x64)
		TESAttackDamageForm attackDamageForm;  // +0x68 (attackDamage +0x6C)
		std::uint8_t        pad70[0x08];       // +0x70
		BGSEquipType        equipType;         // +0x78
		std::uint8_t        pad80[0x28];       // +0x80
		BGSKeywordForm      keywordForm;       // +0xA8
		std::uint8_t        padB4[0x0C];       // +0xB4
		WeaponData          weaponData;        // +0xC0
		std::uint8_t        padF4[0x34];       // +0xF4
		TESObjectWEAP*      templateWeapon;    // +0x128 (CNAM)

		[[nodiscard]] WEAPON_TYPE   GetWeaponType() const noexcept { return weaponData.animationType; }
		[[nodiscard]] float         GetWeight() const noexcept { return weightForm.weight; }
		[[nodiscard]] std::uint16_t GetAttackDamage() const noexcept { return attackDamageForm.GetAttackDamage(); }
		bool                        AddKeywords(const std::vector<BGSKeyword*>& a_kws) { return keywordForm.AddKeywords(a_kws); }
	};
	static_assert(offsetof(TESObjectWEAP, enchantable) == 0x4C);
	static_assert(offsetof(TESObjectWEAP, weightForm) == 0x60);
	static_assert(offsetof(TESObjectWEAP, attackDamageForm) == 0x68);
	static_assert(offsetof(TESObjectWEAP, keywordForm) == 0xA8);
	static_assert(offsetof(TESObjectWEAP, weaponData) == 0xC0);
	static_assert(offsetof(TESObjectWEAP, weaponData) + offsetof(TESObjectWEAP::WeaponData, skill) == 0xE4);
	static_assert(offsetof(TESObjectWEAP, weaponData) + offsetof(TESObjectWEAP::WeaponData, animationType) == 0xF1);
	static_assert(offsetof(TESObjectWEAP, templateWeapon) == 0x128);
	template <> struct RTTITraits<TESObjectWEAP> { static constexpr std::uintptr_t id = RTTI::TESObjectWEAP; };

	// =========================================================================
	// 8. TESAmmo (kTypeID = 42, vtable 0x010822B4)
	// =========================================================================
	class TESAmmo : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::Ammo;

		struct AMMO_DATA
		{
			BGSProjectile* projectile; // +0x00 (+0x8C)
			std::uint32_t  flags;      // +0x04 (+0x90): bit 2 (0x4) = kNonBolt
			float          damage;     // +0x08 (+0x94)
		};

		std::uint8_t   pad14[0x6C]; // +0x14
		BGSKeywordForm keywordForm; // +0x80
		AMMO_DATA      data;        // +0x8C

		[[nodiscard]] bool IsBolt() const noexcept { return (data.flags & 0x4u) == 0; }
		bool               AddKeywords(const std::vector<BGSKeyword*>& a_kws) { return keywordForm.AddKeywords(a_kws); }
	};
	static_assert(offsetof(TESAmmo, keywordForm) == 0x80);
	static_assert(offsetof(TESAmmo, data) == 0x8C);
	static_assert(offsetof(TESAmmo, data) + offsetof(TESAmmo::AMMO_DATA, damage) == 0x94);
	template <> struct RTTITraits<TESAmmo> { static constexpr std::uintptr_t id = RTTI::TESAmmo; };

	// =========================================================================
	// 9. TESObjectBOOK (kTypeID = 27, vtable 0x01084B0C, slot 0x13 = 0x004A38C0)
	// =========================================================================
	class TESObjectBOOK : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::Book;
		static constexpr std::uintptr_t VTABLE_PRIMARY = 0x01084B0C;

		struct OBJ_BOOK
		{
			enum Flag : std::uint8_t
			{
				kAdvancesActorValue = 1u << 0,
				kTeachesSpell = 1u << 2
			};

			std::uint8_t  flags;  // +0x00 (+0x94)
			std::uint8_t  type;   // +0x01 (+0x95)
			std::uint16_t pad02;  // +0x02 (+0x96)
			union Teaches
			{
				ActorValue actorValueToAdvance;
				SpellItem* spell;
			} teaches;            // +0x04 (+0x98)
		};

		std::uint8_t   pad14[0x74]; // +0x14
		BGSKeywordForm keywordForm; // +0x88
		OBJ_BOOK       data;        // +0x94

		[[nodiscard]] bool       TeachesSkill() const noexcept { return (data.flags & OBJ_BOOK::kAdvancesActorValue) != 0; }
		[[nodiscard]] bool       TeachesSpell() const noexcept { return (data.flags & OBJ_BOOK::kTeachesSpell) != 0; }
		[[nodiscard]] SpellItem* GetSpell() const noexcept { return TeachesSpell() ? data.teaches.spell : nullptr; }
		[[nodiscard]] ActorValue GetSkill() const noexcept { return TeachesSkill() ? data.teaches.actorValueToAdvance : ActorValue::kNone; }
		bool                     AddKeywords(const std::vector<BGSKeyword*>& a_kws) { return keywordForm.AddKeywords(a_kws); }
	};
	static_assert(offsetof(TESObjectBOOK, keywordForm) == 0x88);
	static_assert(offsetof(TESObjectBOOK, data) == 0x94);
	static_assert(offsetof(TESObjectBOOK, data) + offsetof(TESObjectBOOK::OBJ_BOOK, teaches) == 0x98);
	template <> struct RTTITraits<TESObjectBOOK> { static constexpr std::uintptr_t id = RTTI::TESObjectBOOK; };

	// =========================================================================
	// 10. TESObjectMISC (kTypeID = 32), TESKey (kTypeID = 45), TESSoulGem (kTypeID = 52)
	// =========================================================================
	class TESObjectMISC : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::Misc;

		std::uint8_t   pad14[0x68]; // +0x14
		BGSKeywordForm keywordForm; // +0x7C

		bool AddKeywords(const std::vector<BGSKeyword*>& a_kws) { return keywordForm.AddKeywords(a_kws); }
	};
	static_assert(offsetof(TESObjectMISC, keywordForm) == 0x7C);
	template <> struct RTTITraits<TESObjectMISC> { static constexpr std::uintptr_t id = RTTI::TESObjectMISC; };

	class TESKey : public TESObjectMISC
	{
	public:
		static constexpr auto FORMTYPE = FormType::KeyMaster;
	};
	template <> struct RTTITraits<TESKey> { static constexpr std::uintptr_t id = RTTI::TESKey; };

	class TESSoulGem : public TESObjectMISC
	{
	public:
		static constexpr auto FORMTYPE = FormType::SoulGem;

		TESSoulGem* linkedSoulGem; // +0x88
		SOUL_LEVEL  currentSoul;   // +0x8C
		SOUL_LEVEL  soulCapacity;  // +0x8D

		[[nodiscard]] bool       CanHoldNPCSoul() const noexcept { return (formFlags & 0x20000u) != 0; }
		[[nodiscard]] SOUL_LEVEL GetContainedSoul() const noexcept { return currentSoul; }
		[[nodiscard]] SOUL_LEVEL GetMaximumCapacity() const noexcept { return soulCapacity; }
	};
	static_assert(offsetof(TESSoulGem, linkedSoulGem) == 0x88);
	static_assert(offsetof(TESSoulGem, currentSoul) == 0x8C);
	static_assert(offsetof(TESSoulGem, soulCapacity) == 0x8D);
	template <> struct RTTITraits<TESSoulGem> { static constexpr std::uintptr_t id = RTTI::TESSoulGem; };

	// =========================================================================
	// 11. TESObjectACTI (24), BGSTalkingActivator (25), TESFlora (39), TESFurniture (40)
	// =========================================================================
	class TESObjectACTI : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::Activator;

		std::uint8_t   pad14[0x3C]; // +0x14
		BGSKeywordForm keywordForm; // +0x50
		std::uint8_t   pad5C[0x08]; // +0x5C
		TESWaterForm*  waterForm;   // +0x64 (WNAM)
		std::uint8_t   pad68[0x04]; // +0x68

		[[nodiscard]] TESWaterForm* GetWaterType() const noexcept { return waterForm; }
		bool                        AddKeywords(const std::vector<BGSKeyword*>& a_kws) { return keywordForm.AddKeywords(a_kws); }
	};
	static_assert(offsetof(TESObjectACTI, keywordForm) == 0x50);
	static_assert(offsetof(TESObjectACTI, waterForm) == 0x64);
	template <> struct RTTITraits<TESObjectACTI> { static constexpr std::uintptr_t id = RTTI::TESObjectACTI; };

	class BGSTalkingActivator : public TESObjectACTI
	{
	public:
		static constexpr auto FORMTYPE = FormType::TalkingActivator;

		std::uint8_t  pad6C[0x04]; // +0x6C
		BGSVoiceType* voiceType;   // +0x70 (VNAM)

		[[nodiscard]] BGSVoiceType* GetObjectVoiceType() const noexcept { return voiceType; }
	};
	static_assert(offsetof(BGSTalkingActivator, voiceType) == 0x70);
	template <> struct RTTITraits<BGSTalkingActivator> { static constexpr std::uintptr_t id = RTTI::BGSTalkingActivator; };

	class TESFlora : public TESObjectACTI
	{
	public:
		static constexpr auto FORMTYPE = FormType::Flora;

		TESProduceForm produceForm; // +0x6C (produceItem +0x74)
	};
	static_assert(offsetof(TESFlora, produceForm) == 0x6C);
	static_assert(offsetof(TESFlora, produceForm) + offsetof(TESProduceForm, produceItem) == 0x74);
	template <> struct RTTITraits<TESFlora> { static constexpr std::uintptr_t id = RTTI::TESFlora; };

	class TESFurniture : public TESObjectACTI
	{
	public:
		static constexpr auto FORMTYPE = FormType::Furniture;

		enum class ActiveMarker : std::uint32_t
		{
			kIsPerch  = 1u << 25,
			kCanLean  = 1u << 29,
			kCanSit   = 1u << 30,
			kCanSleep = 1u << 31
		};

		struct WorkBenchData
		{
			enum class BenchType : std::uint8_t
			{
				kNone = 0,
				kCreateObject = 1,
				kSmithingWeapon = 2,
				kEnchanting = 3,
				kEnchantingExperiment = 4,
				kAlchemy = 5,
				kAlchemyExperiment = 6,
				kSmithingArmor = 7
			};

			BenchType    benchType; // +0x00 (+0x78)
			std::int8_t  usesSkill; // +0x01 (+0x79)
		};

		std::uint8_t                             pad6C[0x0C];    // +0x6C
		WorkBenchData                            workBenchData;  // +0x78 (WBDT)
		std::uint16_t                            pad7A;          // +0x7A
		REX::EnumSet<ActiveMarker, std::uint32_t> furnFlags;     // +0x7C (MNAM)
		SpellItem*                               associatedForm; // +0x80 (NAM1)
	};
	static_assert(offsetof(TESFurniture, workBenchData) == 0x78);
	static_assert(offsetof(TESFurniture, furnFlags) == 0x7C);
	static_assert(offsetof(TESFurniture, associatedForm) == 0x80);
	template <> struct RTTITraits<TESFurniture> { static constexpr std::uintptr_t id = RTTI::TESFurniture; };

	// =========================================================================
	// 12. BGSLocation (kTypeID = 104, vtable 0x0108669C)
	// =========================================================================
	class BGSLocation : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::Location;

		TESFullName    fullName;               // +0x14
		BGSKeywordForm keywordForm;            // +0x1C
		BGSLocation*   parentLoc;              // +0x28 (PNAM)
		TESFaction*    unreportedCrimeFaction; // +0x2C (CNAM)
		BGSMusicType*  musicType;              // +0x30 (NAM1)

		[[nodiscard]] bool IsParent(const BGSLocation* a_possibleParent) const noexcept
		{
			if (!a_possibleParent) {
				return false;
			}
			for (const BGSLocation* loc = parentLoc; loc; loc = loc->parentLoc) {
				if (loc == a_possibleParent) {
					return true;
				}
			}
			return false;
		}
		bool AddKeywords(const std::vector<BGSKeyword*>& a_kws) { return keywordForm.AddKeywords(a_kws); }
	};
	static_assert(offsetof(BGSLocation, keywordForm) == 0x1C);
	static_assert(offsetof(BGSLocation, parentLoc) == 0x28);
	static_assert(offsetof(BGSLocation, unreportedCrimeFaction) == 0x2C);
	static_assert(offsetof(BGSLocation, musicType) == 0x30);
	template <> struct RTTITraits<BGSLocation> { static constexpr std::uintptr_t id = RTTI::BGSLocation; };

	// =========================================================================
	// 13. TESRace (kTypeID = 14, vtable 0x010A62B4)
	// =========================================================================
	class TESRace : public TESForm
	{
	public:
		static constexpr auto FORMTYPE = FormType::Race;

		struct RACE_DATA
		{
			std::uint8_t  pad00[0x20]; // +0x00 (+0x80)
			std::uint32_t flags;       // +0x20 (+0xA0): kChild = 0x4
			std::uint8_t  pad24[0x80]; // +0x24 (+0xA4)
		};

		TESFullName        fullName;        // +0x14
		std::uint8_t       pad1C[0x0C];     // +0x1C (TESDescription)
		TESSpellList       spellList;       // +0x28 (actorEffects +0x2C)
		BGSSkinForm        skinForm;        // +0x30 (skin +0x34)
		BGSBipedObjectForm bipedModel;      // +0x38
		BGSKeywordForm     keywordForm;     // +0x44
		std::uint8_t       pad50[0x30];     // +0x50
		RACE_DATA          data;            // +0x80
		std::uint8_t       pad124[0xAC];    // +0x124
		BSFixedString      formEditorID;    // +0x1D0 (verified in TESRace::GetFormEditorID 0x0057A950)
		std::uint8_t       pad1D4[0x08];    // +0x1D4
		BGSArtObject*      dismemberBlood;  // +0x1DC (verified in TESRace::InitItem 0x0057ABD0 -> sub_4024F0)

		bool AddKeywords(const std::vector<BGSKeyword*>& a_kws) { return keywordForm.AddKeywords(a_kws); }
		[[nodiscard]] std::uint32_t GetNumKeywords() const noexcept { return keywordForm.GetNumKeywords(); }
		template <class Fn>
		void ForEachKeyword(Fn&& a_fn) const { keywordForm.ForEachKeyword(std::forward<Fn>(a_fn)); }
	};
	static_assert(offsetof(TESRace, spellList) == 0x28);
	static_assert(offsetof(TESRace, skinForm) == 0x30);
	static_assert(offsetof(TESRace, keywordForm) == 0x44);
	static_assert(offsetof(TESRace, data) == 0x80);
	static_assert(offsetof(TESRace, data) + offsetof(TESRace::RACE_DATA, flags) == 0xA0);
	static_assert(offsetof(TESRace, formEditorID) == 0x1D0);
	static_assert(offsetof(TESRace, dismemberBlood) == 0x1DC);
	template <> struct RTTITraits<TESRace> { static constexpr std::uintptr_t id = RTTI::TESRace; };
}
