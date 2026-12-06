#pragma once

#include <cstdint>

namespace RE
{
	// Verified in TESV.exe 1.9.32.0.8 via ida-mcp (___RTDynamicCast start=0x00F51DAE, end=0x00F51E83)
	inline constexpr std::uintptr_t RTTI_DynamicCast_Addr = 0x00F51DAE;

	inline void* RuntimeDynamicCast(const void* a_ptr, std::uintptr_t a_fromTypeDesc, std::uintptr_t a_toTypeDesc)
	{
		if (!a_ptr) {
			return nullptr;
		}
		using CastFn = void*(__cdecl*)(const void*, std::int32_t, void*, void*, std::int32_t);
		return reinterpret_cast<CastFn>(RTTI_DynamicCast_Addr)(
			a_ptr,
			0,
			reinterpret_cast<void*>(a_fromTypeDesc),
			reinterpret_cast<void*>(a_toTypeDesc),
			0);
	}

	// All TypeDescriptor (??_R0?AV...@@8) addresses verified directly in TESV.exe.i64
	namespace RTTI
	{
		inline constexpr std::uintptr_t TESForm             = 0x0123B000;
		inline constexpr std::uintptr_t BGSKeywordForm      = 0x0123B0F4;
		inline constexpr std::uintptr_t TESFullName         = 0x0123B0D8;
		inline constexpr std::uintptr_t TESModel            = 0x0123B138;
		inline constexpr std::uintptr_t BGSEquipType        = 0x0123B1C0;
		inline constexpr std::uintptr_t BGSKeyword          = 0x0123D1B4;
		inline constexpr std::uintptr_t TESObjectARMO       = 0x0123EFE8;
		inline constexpr std::uintptr_t TESObjectWEAP       = 0x0123EAFC;
		inline constexpr std::uintptr_t TESAmmo             = 0x0123D08C;
		inline constexpr std::uintptr_t EffectSetting       = 0x0123B6F0;
		inline constexpr std::uintptr_t AlchemyItem         = 0x0123B06C;
		inline constexpr std::uintptr_t ScrollItem          = 0x0123C088;
		inline constexpr std::uintptr_t BGSLocation         = 0x012436A0;
		inline constexpr std::uintptr_t IngredientItem      = 0x0123BB38;
		inline constexpr std::uintptr_t TESObjectBOOK       = 0x01242FB8;
		inline constexpr std::uintptr_t TESObjectMISC       = 0x0123EA74;
		inline constexpr std::uintptr_t TESKey              = 0x0123D0A4;
		inline constexpr std::uintptr_t TESSoulGem          = 0x012435F8;
		inline constexpr std::uintptr_t SpellItem           = 0x0123B018;
		inline constexpr std::uintptr_t TESObjectACTI       = 0x0123EAC8;
		inline constexpr std::uintptr_t TESFlora            = 0x0124275C;
		inline constexpr std::uintptr_t TESFurniture        = 0x01242880;
		inline constexpr std::uintptr_t TESRace             = 0x0123FBA0;
		inline constexpr std::uintptr_t BGSTalkingActivator = 0x01242328;
		inline constexpr std::uintptr_t EnchantmentItem     = 0x0123BA44;
		inline constexpr std::uintptr_t MagicItem           = 0x0123B088;
		inline constexpr std::uintptr_t BGSListForm         = 0x0123BA64;
		inline constexpr std::uintptr_t BGSProjectile       = 0x0123B2D8;
		inline constexpr std::uintptr_t TESEffectShader     = 0x0123B310;
		inline constexpr std::uintptr_t BGSReferenceEffect  = 0x0123B934;
		inline constexpr std::uintptr_t BGSArtObject        = 0x0123B330;
		inline constexpr std::uintptr_t BGSMusicType        = 0x0123D7C0;
		inline constexpr std::uintptr_t TESFaction          = 0x0123D050;
		inline constexpr std::uintptr_t BGSEquipSlot        = 0x012569D8;
		inline constexpr std::uintptr_t BGSVoiceType        = 0x0123EAAC;
		inline constexpr std::uintptr_t TESLevItem          = 0x0123F268;
		inline constexpr std::uintptr_t TESWaterForm        = 0x0123D800;
		inline constexpr std::uintptr_t BGSPerk             = 0x0123B958;

		// Phase 3 (SPID) — verified in TESV.exe.i64
		inline constexpr std::uintptr_t TESNPC                    = 0x0123EA40;
		inline constexpr std::uintptr_t TESActorBase              = 0x0123D0F8;
		inline constexpr std::uintptr_t TESActorBaseData          = 0x0123F1B8;
		inline constexpr std::uintptr_t Actor                     = 0x0123EA2C;
		inline constexpr std::uintptr_t Character                 = 0x01270EF4;
		inline constexpr std::uintptr_t PlayerCharacter           = 0x01277F1C;
		inline constexpr std::uintptr_t TESObjectREFR             = 0x0123D0BC;
		inline constexpr std::uintptr_t TESBoundObject            = 0x0123B0A0;
		inline constexpr std::uintptr_t TESClass                  = 0x012591C4;
		inline constexpr std::uintptr_t TESCombatStyle            = 0x0123D0D8;
		inline constexpr std::uintptr_t TESPackage                = 0x0123CFE0;
		inline constexpr std::uintptr_t TESShout                  = 0x0123FBD4;
		inline constexpr std::uintptr_t TESLevSpell               = 0x0123FBB8;
		inline constexpr std::uintptr_t BGSOutfit                 = 0x0124219C;
		inline constexpr std::uintptr_t TESObjectARMA             = 0x01242EA4;
		inline constexpr std::uintptr_t BGSPerkRankArray          = 0x0123EF74;
		inline constexpr std::uintptr_t TESSpellList              = 0x0123F0C4;
		inline constexpr std::uintptr_t TESContainer              = 0x0123F178;
		inline constexpr std::uintptr_t BGSSkinForm               = 0x0123EFCC;
		inline constexpr std::uintptr_t BGSOverridePackCollection = 0x0123EF2C;
		inline constexpr std::uintptr_t TESAIForm                 = 0x0123F1D8;
		inline constexpr std::uintptr_t TESRaceForm               = 0x0123F0E0;
		inline constexpr std::uintptr_t TESObjectCELL             = 0x0123D880;
	}

	template <class T>
	struct RTTITraits
	{
		static constexpr std::uintptr_t id = 0;
	};
}
