// 12-constructible_from — std::constructible_from<T, Args...> (ISO [concept.constructible])
// 引入动机：destructible<T> && is_constructible_v<T, Args...>。
// 穿透用例：约束模板 + 显式/私有/删除/多参/initializer_list/引用/void 边界。
#include <concepts>
#include <iostream>
#include <type_traits>
#include <initializer_list>

struct S { S(int) {} S(int, int) {} explicit S(double) {} S(std::initializer_list<int>) {} };
struct Priv { private: Priv(int) {} };
struct Del { Del(int) = delete; };
struct OnlyX { OnlyX() = default; };

template <std::constructible_from<int> T> int mk() { return 1; }
template <class T, class... A> requires std::constructible_from<T, A...> int mkA() { return 2; }

int main() {
  std::cout << "use=" << mk<int>() << ',' << mk<long>() << ',' << mkA<S, int>() << ',' << mkA<S, double>()
            << ',' << mkA<S, int, int>() << ',' << mkA<S, std::initializer_list<int>>()
            << "|c=" << std::constructible_from<S, int> << std::constructible_from<S, double>
            << std::constructible_from<S, int, int> << std::constructible_from<S, std::initializer_list<int>>
            << std::constructible_from<S, int, int, int> << std::constructible_from<S>
            << std::constructible_from<Priv, int> << std::constructible_from<Del, int>
            << std::constructible_from<OnlyX> << std::constructible_from<int, int> << std::constructible_from<int, double>
            << std::constructible_from<int, void*> << std::constructible_from<int&, int>
            << std::constructible_from<int&> << std::constructible_from<void>
            << "|eq=" << (std::constructible_from<S, int> == std::is_constructible_v<S, int>)
            << (std::constructible_from<Del, int> == std::is_constructible_v<Del, int>)
            << (std::constructible_from<int&, int> == std::is_constructible_v<int&, int>)
            << '\n';
  return 0;
}
