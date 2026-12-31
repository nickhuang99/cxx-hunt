#include <type_traits>

template<class T, class = void>
struct S : std::false_type {};

template<class T>
struct S<T, std::enable_if_t<std::is_void_v<decltype(T::foo(-1))>>> : std::true_type {};

struct T {
	static constexpr void foo(int x) __attribute__((diagnose_if(sizeof(x) != 0, "bad", "error"))) {
	}
	static constexpr void foo(long x) __attribute__((diagnose_if(sizeof(x) != 0, "bad", "warning"))) {
	}
};

int main() {
	static_assert(S<T>::value);
}
