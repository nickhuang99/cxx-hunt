#include <tuple>
using u64 = unsigned long long;
template<std::size_t I, class... Ts>
using element_t =
    Ts...[I];
template<class... Ts>
using first_t = element_t<0, Ts...>;
template<class... Ts>
using last_t = element_t<sizeof...(Ts) - 1, Ts...>;
template<class... Ts>
using middle_t = element_t<sizeof...(Ts) / 2, Ts...>;
template<class T>
concept Word = std::unsigned_integral<std::remove_cvref_t<T>>
            && (sizeof(std::remove_cvref_t<T>) <= sizeof(u64));
template<class... Ts>
concept Words = (sizeof...(Ts) > 0) && (Word<Ts> && ...);
template<class... Ts>
concept Indexed = Words<Ts...> && requires {
    typename first_t<Ts...>;
};
template<class... Ts>
concept Multi = Indexed<Ts...> && (sizeof...(Ts) > 1);
template<class... Ts>
concept Wide = Multi<Ts...>
            && (sizeof(first_t<Ts...>) <= sizeof(last_t<Ts...>));
template<class... Ts>
concept Symmetric = Wide<Ts...>
                 && std::same_as<first_t<Ts...>, last_t<Ts...>>;
template<unsigned Kind, class... Ts>
struct packet {};
template<class... Ts>
    requires Symmetric<Ts...>
packet(Ts...) -> packet<4, Ts...>;
static_assert(!requires { packet{}; });
