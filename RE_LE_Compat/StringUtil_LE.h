#pragma once

#include <algorithm>
#include <cctype>
#include <charconv>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <format>
#include <random>
#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

#include <spdlog/spdlog.h>
#include <SimpleIni.h>

#ifdef ERROR
#undef ERROR
#endif

namespace REX
{
	// Logging wrappers backed by spdlog
	template <class... Args>
	inline void INFO(spdlog::format_string_t<Args...> a_fmt, Args&&... a_args)
	{
		spdlog::info(a_fmt, std::forward<Args>(a_args)...);
	}

	template <class... Args>
	inline void WARN(spdlog::format_string_t<Args...> a_fmt, Args&&... a_args)
	{
		spdlog::warn(a_fmt, std::forward<Args>(a_args)...);
	}

	template <class... Args>
	inline void ERROR(spdlog::format_string_t<Args...> a_fmt, Args&&... a_args)
	{
		spdlog::error(a_fmt, std::forward<Args>(a_args)...);
	}

	template <class... Args>
	inline void CRITICAL(spdlog::format_string_t<Args...> a_fmt, Args&&... a_args)
	{
		spdlog::critical(a_fmt, std::forward<Args>(a_args)...);
	}

	// Enum & EnumSet helpers matching CommonLibSSE/REX surface
	template <class E, class U = std::underlying_type_t<E>>
	class Enum
	{
	public:
		constexpr Enum() noexcept = default;
		constexpr Enum(E a_val) noexcept : _impl(static_cast<U>(a_val)) {}
		constexpr Enum& operator=(E a_val) noexcept
		{
			_impl = static_cast<U>(a_val);
			return *this;
		}
		[[nodiscard]] constexpr E    get() const noexcept { return static_cast<E>(_impl); }
		[[nodiscard]] constexpr U    underlying() const noexcept { return _impl; }
		constexpr bool               operator==(E a_rhs) const noexcept { return get() == a_rhs; }
		constexpr bool               operator!=(E a_rhs) const noexcept { return get() != a_rhs; }
		constexpr operator E() const noexcept { return get(); }

	private:
		U _impl{ 0 };
	};

	template <class E, class U = std::underlying_type_t<E>>
	class EnumSet
	{
	public:
		constexpr EnumSet() noexcept = default;
		constexpr EnumSet(U a_val) noexcept : _impl(a_val) {}
		constexpr EnumSet(E a_val) noexcept : _impl(static_cast<U>(a_val)) {}

		[[nodiscard]] constexpr bool all(E a_flag) const noexcept
		{
			return (_impl & static_cast<U>(a_flag)) == static_cast<U>(a_flag);
		}
		[[nodiscard]] constexpr bool any(E a_flag) const noexcept
		{
			return (_impl & static_cast<U>(a_flag)) != 0;
		}
		[[nodiscard]] constexpr bool none(E a_flag) const noexcept
		{
			return (_impl & static_cast<U>(a_flag)) == 0;
		}
		[[nodiscard]] constexpr U underlying() const noexcept { return _impl; }

	private:
		U _impl{ 0 };
	};

	template <class T>
	class TSingleton
	{
	public:
		static T* GetSingleton()
		{
			static T singleton;
			return &singleton;
		}

	protected:
		TSingleton() = default;
		~TSingleton() = default;
		TSingleton(const TSingleton&) = delete;
		TSingleton& operator=(const TSingleton&) = delete;
	};

	// FNV-1a 32-bit hash & Szudzik pairing (matching CommonLibSSE/REX)
	template <class T = std::string_view>
	constexpr std::uint32_t FNV1A_32(std::string_view a_str) noexcept
	{
		std::uint32_t hash = 2166136261u;
		for (unsigned char c : a_str) {
			hash ^= c;
			hash *= 16777619u;
		}
		return hash;
	}

	constexpr std::uint64_t SZUDZIK_PAIR(std::uint64_t a_x, std::uint64_t a_y) noexcept
	{
		return a_x >= a_y ? (a_x * a_x + a_x + a_y) : (a_y * a_y + a_x);
	}

	template <class T>
	class TRandom
	{
	public:
		TRandom() : _engine(std::random_device{}()) {}
		explicit TRandom(std::uint64_t a_seed) : _engine(static_cast<std::mt19937_64::result_type>(a_seed)) {}

		T Generate(T a_min, T a_max)
		{
			if constexpr (std::is_floating_point_v<T>) {
				std::uniform_real_distribution<T> dist(a_min, a_max);
				return dist(_engine);
			} else {
				std::uniform_int_distribution<T> dist(a_min, a_max);
				return dist(_engine);
			}
		}

	private:
		std::mt19937_64 _engine;
	};

	class FTimer
	{
	public:
		void Start() { _start = std::chrono::steady_clock::now(); }
		void Stop() { _end = std::chrono::steady_clock::now(); }

		[[nodiscard]] std::string GetDurationString_us() const
		{
			const auto us = std::chrono::duration_cast<std::chrono::microseconds>(_end - _start).count();
			return std::format("{}us", us);
		}
		[[nodiscard]] std::string GetDurationString_ms() const
		{
			const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(_end - _start).count();
			return std::format("{}ms", ms);
		}

	private:
		std::chrono::steady_clock::time_point _start{};
		std::chrono::steady_clock::time_point _end{};
	};

	namespace STR
	{
		inline constexpr std::uint32_t CONST_HASH(std::string_view a_str) noexcept
		{
			return FNV1A_32(a_str);
		}

		namespace literals
		{
			inline constexpr std::uint32_t operator""_h(const char* a_str, std::size_t a_len) noexcept
			{
				return FNV1A_32(std::string_view(a_str, a_len));
			}
		}

		inline std::string TO_LOWER(std::string_view a_str)
		{
			std::string out(a_str);
			std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) {
				return static_cast<char>(std::tolower(c));
			});
			return out;
		}

		inline bool IEQUALS(std::string_view a_lhs, std::string_view a_rhs) noexcept
		{
			if (a_lhs.size() != a_rhs.size()) {
				return false;
			}
			for (std::size_t i = 0; i < a_lhs.size(); ++i) {
				if (std::tolower(static_cast<unsigned char>(a_lhs[i])) !=
					std::tolower(static_cast<unsigned char>(a_rhs[i]))) {
					return false;
				}
			}
			return true;
		}

		inline void TRIM(std::string& a_str)
		{
			auto notSpace = [](unsigned char c) { return !std::isspace(c); };
			a_str.erase(a_str.begin(), std::find_if(a_str.begin(), a_str.end(), notSpace));
			a_str.erase(std::find_if(a_str.rbegin(), a_str.rend(), notSpace).base(), a_str.end());
		}

		inline std::vector<std::string> SPLIT(std::string_view a_str, std::string_view a_delim)
		{
			std::vector<std::string> result;
			std::size_t              start = 0;
			while (start <= a_str.size()) {
				const auto pos = a_str.find(a_delim, start);
				if (pos == std::string_view::npos) {
					result.emplace_back(a_str.substr(start));
					break;
				}
				result.emplace_back(a_str.substr(start, pos - start));
				start = pos + a_delim.size();
			}
			return result;
		}

		inline bool IS_ONLY_DIGIT(std::string_view a_str) noexcept
		{
			if (a_str.empty()) {
				return false;
			}
			return std::all_of(a_str.begin(), a_str.end(), [](unsigned char c) {
				return std::isdigit(c) != 0;
			});
		}

		inline bool IS_ONLY_HEX(std::string_view a_str, bool a_requirePrefix = false) noexcept
		{
			if (a_str.empty()) {
				return false;
			}
			if (a_str.starts_with("0x") || a_str.starts_with("0X")) {
				a_str.remove_prefix(2);
				if (a_str.empty()) {
					return false;
				}
			} else if (a_requirePrefix) {
				return false;
			}
			return std::all_of(a_str.begin(), a_str.end(), [](unsigned char c) {
				return std::isxdigit(c) != 0;
			});
		}

		template <class T>
		inline T TO_NUM(std::string_view a_str, bool a_hex = false)
		{
			if (a_str.empty()) {
				return static_cast<T>(0);
			}
			if (a_hex && (a_str.starts_with("0x") || a_str.starts_with("0X"))) {
				a_str.remove_prefix(2);
			}
			if constexpr (std::is_enum_v<T>) {
				using U = std::underlying_type_t<T>;
				return static_cast<T>(TO_NUM<U>(a_str, a_hex));
			} else if constexpr (std::is_floating_point_v<T>) {
				T val{};
				auto [ptr, ec] = std::from_chars(a_str.data(), a_str.data() + a_str.size(), val);
				return ec == std::errc{} ? val : static_cast<T>(0);
			} else {
				T val{};
				const int base = a_hex ? 16 : 10;
				auto [ptr, ec] = std::from_chars(a_str.data(), a_str.data() + a_str.size(), val, base);
				return ec == std::errc{} ? val : static_cast<T>(0);
			}
		}

		inline void REPLACE_FIRST_INSTANCE(std::string& a_str, std::string_view a_from, std::string_view a_to)
		{
			if (const auto pos = a_str.find(a_from); pos != std::string::npos) {
				a_str.replace(pos, a_from.size(), a_to);
			}
		}
	}
}

namespace clib_util::distribution
{
	inline bool is_valid_entry(std::string_view a_str) noexcept
	{
		while (!a_str.empty() && std::isspace(static_cast<unsigned char>(a_str.front()))) {
			a_str.remove_prefix(1);
		}
		while (!a_str.empty() && std::isspace(static_cast<unsigned char>(a_str.back()))) {
			a_str.remove_suffix(1);
		}
		return !a_str.empty() && !REX::STR::IEQUALS(a_str, "NONE");
	}

	inline std::vector<std::string> split_entry(const std::string& a_str, std::string_view a_delim = ",")
	{
		if (!is_valid_entry(a_str)) {
			return {};
		}
		auto parts = REX::STR::SPLIT(a_str, a_delim);
		for (auto& p : parts) {
			REX::STR::TRIM(p);
		}
		std::erase_if(parts, [](const std::string& s) { return !is_valid_entry(s); });
		return parts;
	}

	inline std::vector<std::string> get_configs(std::string_view a_folder, std::string_view a_suffix, std::string_view a_ext = ".ini")
	{
		std::vector<std::string> configs;
		std::error_code          ec;
		const std::filesystem::path dir(a_folder);
		if (!std::filesystem::exists(dir, ec)) {
			return configs;
		}
		for (const auto& entry : std::filesystem::directory_iterator(dir, ec)) {
			if (!entry.is_regular_file(ec)) {
				continue;
			}
			const auto path = entry.path();
			const auto ext = path.extension().string();
			if (!REX::STR::IEQUALS(ext, a_ext)) {
				continue;
			}
			const auto stem = path.stem().string();
			if (stem.size() >= a_suffix.size() &&
				REX::STR::IEQUALS(std::string_view(stem).substr(stem.size() - a_suffix.size()), a_suffix)) {
				configs.push_back(path.string());
			}
		}
		std::sort(configs.begin(), configs.end());
		return configs;
	}
}

// No-op MergeMapper shim for LE (SE-only plugin omitted per design)
struct MergeMapperShim
{
	std::uint32_t GetBuildNumber() const noexcept { return 0; }
	bool isMerge(const char*) const noexcept { return false; }
	std::pair<const char*, std::uint32_t> GetNewFormID(const char* a_modName, std::uint32_t a_formID) const noexcept
	{
		return { a_modName, a_formID };
	}
	std::pair<const char*, std::uint32_t> GetOriginalFormID(const char* a_modName, std::uint32_t a_formID) const noexcept
	{
		return { a_modName, a_formID };
	}
};
inline MergeMapperShim* g_mergeMapperInterface = nullptr;

namespace MergeMapperPluginAPI
{
	inline void GetMergeMapperInterface001() noexcept {}
}
