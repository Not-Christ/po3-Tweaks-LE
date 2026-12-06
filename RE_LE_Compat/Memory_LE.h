#pragma once

#include <Windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <shared_mutex>
#include <string>
#include <string_view>

namespace RE
{
	// Verified in TESV.exe 1.9.32.0.8 via ida-mcp:
	//   g_formHeap          = 0x01B418B0
	//   Heap::Allocate      = 0x00A48D60
	//   Heap::Free          = 0x00A487B0
	//   FormHeap_Allocate   = 0x004017F0 (__cdecl -> Heap::Allocate(dword_1B418B0, size, 0, 0))
	//   FormHeap_Free       = 0x004017D0 (__cdecl -> Heap::Free(dword_1B418B0, ptr, 0))
	inline void* FormHeap_Allocate(std::size_t a_size)
	{
		using Fn = void*(__cdecl*)(std::size_t);
		return reinterpret_cast<Fn>(0x004017F0)(a_size);
	}

	inline void FormHeap_Free(void* a_ptr)
	{
		if (a_ptr) {
			using Fn = void(__cdecl*)(void*);
			reinterpret_cast<Fn>(0x004017D0)(a_ptr);
		}
	}

	// Verified in TESV.exe 1.9.32.0.8 (BGSKeyword::SetFormEditorID 0x004B24E0 & dtor 0x0054DDA0):
	//   BSFixedString::ctor(const char*) = 0x00A511C0 (__thiscall)
	//   BSFixedString::Set(const BSFixedString&) = 0x00A51280 (__thiscall)
	//   BSFixedString::Release() = 0x00A511B0 (__thiscall)
	class BSFixedString
	{
	public:
		BSFixedString() noexcept = default;

		explicit BSFixedString(const char* a_str)
		{
			if (a_str && a_str[0] != '\0') {
				using CtorFn = BSFixedString*(__thiscall*)(BSFixedString*, const char*);
				reinterpret_cast<CtorFn>(0x00A511C0)(this, a_str);
			}
		}

		BSFixedString(std::string_view a_sv)
		{
			if (!a_sv.empty()) {
				std::string tmp(a_sv);
				using CtorFn = BSFixedString*(__thiscall*)(BSFixedString*, const char*);
				reinterpret_cast<CtorFn>(0x00A511C0)(this, tmp.c_str());
			}
		}

		BSFixedString(const BSFixedString& a_rhs)
		{
			if (a_rhs._data) {
				using SetFn = BSFixedString*(__thiscall*)(BSFixedString*, const BSFixedString*);
				reinterpret_cast<SetFn>(0x00A51280)(this, &a_rhs);
			}
		}

		BSFixedString& operator=(const BSFixedString& a_rhs)
		{
			if (this != &a_rhs) {
				using SetFn = BSFixedString*(__thiscall*)(BSFixedString*, const BSFixedString*);
				reinterpret_cast<SetFn>(0x00A51280)(this, &a_rhs);
			}
			return *this;
		}

		BSFixedString& operator=(const char* a_str)
		{
			BSFixedString tmp(a_str);
			*this = tmp;
			return *this;
		}

		BSFixedString& operator=(std::string_view a_sv)
		{
			BSFixedString tmp(a_sv);
			*this = tmp;
			return *this;
		}

		~BSFixedString()
		{
			if (_data) {
				using RelFn = void(__thiscall*)(BSFixedString*);
				reinterpret_cast<RelFn>(0x00A511B0)(this);
			}
		}

		[[nodiscard]] const char* c_str() const noexcept { return _data ? _data : ""; }
		[[nodiscard]] const char* data() const noexcept { return _data; }
		[[nodiscard]] bool        empty() const noexcept { return !_data || _data[0] == '\0'; }
		[[nodiscard]] std::size_t size() const noexcept { return _data ? std::strlen(_data) : 0; }

		operator std::string_view() const noexcept { return _data ? std::string_view(_data) : std::string_view{}; }

		[[nodiscard]] bool operator==(const BSFixedString& a_rhs) const noexcept
		{
			if (_data == a_rhs._data) {
				return true;
			}
			return _data && a_rhs._data && ::_stricmp(_data, a_rhs._data) == 0;
		}
		[[nodiscard]] bool operator==(const char* a_rhs) const noexcept
		{
			if (!a_rhs) {
				return empty();
			}
			return ::_stricmp(c_str(), a_rhs) == 0;
		}
		[[nodiscard]] bool operator==(std::string_view a_rhs) const noexcept
		{
			const std::string_view lhs = *this;
			if (lhs.size() != a_rhs.size()) {
				return false;
			}
			return ::_strnicmp(lhs.data(), a_rhs.data(), lhs.size()) == 0;
		}

	private:
		const char* _data{ nullptr };
	};
	static_assert(sizeof(BSFixedString) == 0x04);

	// Verified in TESV.exe 1.9.32.0.8:
	//   BSTArrayHeapAllocator::_Allocate_Impl = 0x00A49C60 (FormHeap)
	//   BSTArrayHeapAllocator::_Resize_Impl   = 0x00A49CA0 (FormHeap)
	//   BSTArrayHeapAllocator::_Free_Impl     = 0x00A49D90 (FormHeap)
	// Layout: +0x00 T* data, +0x04 uint32_t capacity, +0x08 uint32_t count (0x0C bytes)
	template <class T>
	class BSTArray
	{
	public:
		using value_type = T;
		using size_type = std::uint32_t;
		using iterator = T*;
		using const_iterator = const T*;

		[[nodiscard]] T*            data() noexcept { return _data; }
		[[nodiscard]] const T*      data() const noexcept { return _data; }
		[[nodiscard]] size_type     size() const noexcept { return _size; }
		[[nodiscard]] size_type     capacity() const noexcept { return _capacity; }
		[[nodiscard]] bool          empty() const noexcept { return _size == 0; }
		[[nodiscard]] iterator      begin() noexcept { return _data; }
		[[nodiscard]] iterator      end() noexcept { return _data ? _data + _size : nullptr; }
		[[nodiscard]] const_iterator begin() const noexcept { return _data; }
		[[nodiscard]] const_iterator end() const noexcept { return _data ? _data + _size : nullptr; }

		T&       operator[](size_type a_idx) noexcept { return _data[a_idx]; }
		const T& operator[](size_type a_idx) const noexcept { return _data[a_idx]; }

		void reserve(size_type a_newCap)
		{
			if (a_newCap > _capacity) {
				using ResizeFn = bool(__thiscall*)(BSTArray*, size_type, size_type, size_type, size_type, size_type);
				reinterpret_cast<ResizeFn>(0x00A49CA0)(this, a_newCap, _size, 0, 0, sizeof(T));
			}
		}

		void push_back(const T& a_val)
		{
			if (_size >= _capacity) {
				const size_type newCap = _capacity == 0 ? 4u : (_capacity * 2u);
				// Call TESV.exe BSTArrayHeapAllocator::_Resize_Impl (0x00A49CA0) directly
				// so growth uses the exact engine FormHeap & capacity policy.
				using ResizeFn = bool(__thiscall*)(BSTArray*, size_type, size_type, size_type, size_type, size_type);
				if (!reinterpret_cast<ResizeFn>(0x00A49CA0)(this, newCap, _size, 0, 0, sizeof(T))) {
					return;
				}
			}
			_data[_size++] = a_val;
		}

		void emplace_back(const T& a_val) { push_back(a_val); }

		template <class... Args>
		void emplace_back(Args&&... a_args)
		{
			push_back(T{ std::forward<Args>(a_args)... });
		}

	private:
		T*        _data{ nullptr };     // +0x00
		size_type _capacity{ 0 };       // +0x04
		size_type _size{ 0 };           // +0x08
	};
	static_assert(sizeof(BSTArray<void*>) == 0x0C);

	// Verified in TESV.exe 1.9.32.0.8 (BSSimpleList<TESPackage*> Clear 0x005E6C10 -> FormHeap):
	template <class T>
	struct BSSimpleList
	{
		struct Node
		{
			T     item{};
			Node* next{ nullptr };
		};

		struct iterator
		{
			using iterator_category = std::forward_iterator_tag;
			using value_type = T;
			using difference_type = std::ptrdiff_t;
			using pointer = T*;
			using reference = T&;

			Node* cur{ nullptr };

			T&        operator*() const noexcept { return cur->item; }
			iterator& operator++() noexcept
			{
				cur = cur ? cur->next : nullptr;
				return *this;
			}
			iterator operator++(int) noexcept
			{
				iterator tmp = *this;
				++(*this);
				return tmp;
			}
			bool operator==(const iterator& a_rhs) const noexcept { return cur == a_rhs.cur; }
			bool operator!=(const iterator& a_rhs) const noexcept { return cur != a_rhs.cur; }
		};

		struct const_iterator
		{
			using iterator_category = std::forward_iterator_tag;
			using value_type = T;
			using difference_type = std::ptrdiff_t;
			using pointer = const T*;
			using reference = const T&;

			const Node* cur{ nullptr };

			const T&        operator*() const noexcept { return cur->item; }
			const_iterator& operator++() noexcept
			{
				cur = cur ? cur->next : nullptr;
				return *this;
			}
			const_iterator operator++(int) noexcept
			{
				const_iterator tmp = *this;
				++(*this);
				return tmp;
			}
			bool operator==(const const_iterator& a_rhs) const noexcept { return cur == a_rhs.cur; }
			bool operator!=(const const_iterator& a_rhs) const noexcept { return cur != a_rhs.cur; }
		};

		[[nodiscard]] bool empty() const noexcept { return head.item == T{} && head.next == nullptr; }

		[[nodiscard]] iterator begin() noexcept { return empty() ? iterator{ nullptr } : iterator{ &head }; }
		[[nodiscard]] iterator end() noexcept { return iterator{ nullptr }; }
		[[nodiscard]] const_iterator begin() const noexcept { return empty() ? const_iterator{ nullptr } : const_iterator{ &head }; }
		[[nodiscard]] const_iterator end() const noexcept { return const_iterator{ nullptr }; }

		void push_front(const T& a_val)
		{
			if (empty()) {
				head.item = a_val;
				return;
			}
			auto* node = static_cast<Node*>(FormHeap_Allocate(sizeof(Node)));
			if (!node) {
				return;
			}
			node->item = head.item;
			node->next = head.next;
			head.item = a_val;
			head.next = node;
		}

		void insert_at(std::int32_t a_idx, const T& a_val)
		{
			if (a_idx <= 0 || empty()) {
				push_front(a_val);
				return;
			}
			Node* prev = &head;
			std::int32_t idx = 1;
			while (prev->next && idx < a_idx) {
				prev = prev->next;
				++idx;
			}
			auto* node = static_cast<Node*>(FormHeap_Allocate(sizeof(Node)));
			if (!node) {
				return;
			}
			node->item = a_val;
			node->next = prev->next;
			prev->next = node;
		}

		Node head{};
	};
	static_assert(sizeof(BSSimpleList<void*>) == 0x08);

	// Verified in TESV.exe 1.9.32.0.8 (sub_4834A0 calling TESLeveledList::CalculateCurrentFormList 0x00453640):
	//   BSScrapArray layout: +0x00 ScrapHeap* allocator, +0x04 T* data, +0x08 uint32_t capacity, +0x0C uint32_t size
	//   BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable = 0x01079C84 (or use engine BSScrapArrayAllocator::Free 0x00A49AF0)
	template <class T>
	class BSScrapArray
	{
	public:
		BSScrapArray() noexcept = default;
		~BSScrapArray()
		{
			if (_data) {
				using FreeFn = void(__thiscall*)(BSScrapArray*);
				reinterpret_cast<FreeFn>(0x00A49AF0)(this);
				_data = nullptr;
				_capacity = 0;
				_size = 0;
			}
		}

		BSScrapArray(const BSScrapArray&) = delete;
		BSScrapArray& operator=(const BSScrapArray&) = delete;

		[[nodiscard]] T*            data() noexcept { return _data; }
		[[nodiscard]] const T*      data() const noexcept { return _data; }
		[[nodiscard]] std::uint32_t size() const noexcept { return _size; }
		[[nodiscard]] bool          empty() const noexcept { return _size == 0; }
		[[nodiscard]] T*            begin() noexcept { return _data; }
		[[nodiscard]] T*            end() noexcept { return _data ? _data + _size : nullptr; }
		[[nodiscard]] const T*      begin() const noexcept { return _data; }
		[[nodiscard]] const T*      end() const noexcept { return _data ? _data + _size : nullptr; }

	private:
		void*         _allocator{ nullptr }; // +0x00
		T*            _data{ nullptr };      // +0x04
		std::uint32_t _capacity{ 0 };        // +0x08
		std::uint32_t _size{ 0 };            // +0x0C
	};
	static_assert(sizeof(BSScrapArray<void*>) == 0x10);

	// Read/write lock wrappers compatible with CommonLibSSE SPID usage
	using BSReadWriteLock = std::shared_mutex;
	using BSReadLockGuard = std::shared_lock<std::shared_mutex>;
	using BSWriteLockGuard = std::unique_lock<std::shared_mutex>;

	// NiPointer<T> for TESObjectREFR / Actor smart pointers (BSHandleRefObject at +0x14, refCount at +0x18)
	template <class T>
	class NiPointer
	{
	public:
		NiPointer() noexcept = default;
		explicit NiPointer(T* a_ptr) noexcept : _ptr(a_ptr) { TryAttach(); }
		NiPointer(const NiPointer& a_rhs) noexcept : _ptr(a_rhs._ptr) { TryAttach(); }
		NiPointer(NiPointer&& a_rhs) noexcept : _ptr(a_rhs._ptr) { a_rhs._ptr = nullptr; }

		~NiPointer() { TryDetach(); }

		NiPointer& operator=(const NiPointer& a_rhs) noexcept
		{
			if (this != &a_rhs) {
				TryDetach();
				_ptr = a_rhs._ptr;
				TryAttach();
			}
			return *this;
		}

		NiPointer& operator=(NiPointer&& a_rhs) noexcept
		{
			if (this != &a_rhs) {
				TryDetach();
				_ptr = a_rhs._ptr;
				a_rhs._ptr = nullptr;
			}
			return *this;
		}

		[[nodiscard]] T*   get() const noexcept { return _ptr; }
		[[nodiscard]] T*   operator->() const noexcept { return _ptr; }
		[[nodiscard]] T&   operator*() const noexcept { return *_ptr; }
		explicit           operator bool() const noexcept { return _ptr != nullptr; }

		void reset() noexcept
		{
			TryDetach();
			_ptr = nullptr;
		}

	private:
		void TryAttach() noexcept
		{
			if (_ptr) {
				auto* refCount = reinterpret_cast<volatile LONG*>(reinterpret_cast<std::uintptr_t>(_ptr) + 0x18);
				::InterlockedIncrement(refCount);
			}
		}

		void TryDetach() noexcept
		{
			if (_ptr) {
				const auto refObj = reinterpret_cast<std::uintptr_t>(_ptr) + 0x14;
				auto* refCount = reinterpret_cast<volatile LONG*>(refObj + 0x04);
				if ((::InterlockedDecrement(refCount) & 0x3FF) == 0) {
					using DeleteFn = void(__thiscall*)(void*);
					const auto vtbl = *reinterpret_cast<std::uintptr_t* const*>(refObj);
					reinterpret_cast<DeleteFn>(vtbl[1])(reinterpret_cast<void*>(refObj));
				}
			}
		}

		T* _ptr{ nullptr };
	};
	static_assert(sizeof(NiPointer<int>) == 0x04);
}
