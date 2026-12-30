#include <tuple>
#include <type_traits>
#include <string>
template <class...> struct voider { using type = void; };
template <class... T> using void_t = typename voider<T...>::type;
template <class T, class = void> struct probe : std::false_type {};
template <class T> struct probe<T, void_t<decltype(std::get<double>(std::declval<T&>()))>> : std::true_type {};
int main() {
    using Dup  = std::tuple<int, double, double>;   // double occurs twice -> get<double> must fail
    using None = std::tuple<int, std::string>;      // no double at all
    using One  = std::tuple<int, double>;
    std::printf("one=%d dup=%d none=%d\n", (int)probe<One>::value, (int)probe<Dup>::value, (int)probe<None>::value);
    return 0;
}
