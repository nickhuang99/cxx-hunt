#include <type_traits>

template<bool B> using mp_bool = std::integral_constant<bool, B>;

template<class... T> using mp_all = mp_bool<(static_cast<bool>(T::value) && ...)>;
template<class... T> using mp_any = mp_bool<(static_cast<bool>(T::value) || ...)>;

template<bool is_trivially_destructible, bool is_single_buffered, class... T> struct variant_base_impl {};
template<class... T> using variant_base = variant_base_impl<mp_all<std::is_trivially_destructible<T>...>::value, mp_any<mp_all<std::is_nothrow_move_constructible<T>...>, std::is_nothrow_default_constructible<T>...>::value, T...>;

int main()
{
	variant_base<void, int, float>();
}
