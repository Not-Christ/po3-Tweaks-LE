#pragma once

#include <Windows.h>
#include <cstdint>
#include <string>

#include "TESForm_LE.h"

namespace clib_util::editorID
{
	namespace detail
	{
		using GetFormEditorIDFn = const char*(__cdecl*)(std::uint32_t);

		inline GetFormEditorIDFn ResolvePo3Tweaks()
		{
			static const GetFormEditorIDFn fn = []() -> GetFormEditorIDFn {
				if (const HMODULE mod = ::GetModuleHandleA("po3_Tweaks.dll")) {
					return reinterpret_cast<GetFormEditorIDFn>(::GetProcAddress(mod, "GetFormEditorID"));
				}
				return nullptr;
			}();
			return fn;
		}
	}

	inline std::string get_editorID(const RE::TESForm* a_form)
	{
		if (!a_form) {
			return {};
		}
		if (const char* edid = a_form->GetFormEditorID(); edid && edid[0] != '\0') {
			return edid;
		}
		if (const auto fn = detail::ResolvePo3Tweaks()) {
			if (const char* edid = fn(a_form->GetFormID()); edid && edid[0] != '\0') {
				return edid;
			}
		}
		return {};
	}
}
