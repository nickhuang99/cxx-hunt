// 03-convertible_to — std::convertible_to<From,To> (ISO [concept.convertible])
// 穿透用例：约束模板 + 显式/隐式转换、引用、类类型的边界。
#include <concepts>
#include <iostream>
#include <type_traits>
#include <string>

struct Imp { operator int() const { return 7; } };
struct Exp { explicit Exp(int) {} };
struct ExpOp { explicit operator int() const { return 5; } };
struct Deleted { Deleted(int) = delete; };
struct TwoArg { TwoArg(int, int) {} };
struct Base {};
struct Der : Base {};

template <class From, class To> concept C2 = std::convertible_to<From, To>;
template <std::convertible_to<long> T> long widen(T x) { return static_cast<long>(x); }

int main() {
  int i = 3;
  std::cout << "use=" << widen(4) << ',' << widen(3.5) << ',' << widen(short(2)) << ',' << widen(true)
            << "|c=" << std::convertible_to<int, double> << std::convertible_to<double, int>
            << std::convertible_to<int, int> << std::convertible_to<int&, int&>
            << std::convertible_to<int, int&> << std::convertible_to<const int&, int>
            << std::convertible_to<int, const int&> << std::convertible_to<int&, int>
            << std::convertible_to<int&&, int> << std::convertible_to<int, int&&>
            << std::convertible_to<Der*, Base*> << std::convertible_to<Base*, Der*>
            << std::convertible_to<Der, Base> << std::convertible_to<Base, Der>
            << std::convertible_to<Imp, int> << std::convertible_to<int, Exp>
            << std::convertible_to<ExpOp, int> << std::convertible_to<int, ExpOp>
            << std::convertible_to<int, Deleted> << std::convertible_to<int, TwoArg>
            << std::convertible_to<int, std::string> << std::convertible_to<const char*, std::string>
            << std::convertible_to<std::string, const char*>
            << std::convertible_to<int[3], int*> << std::convertible_to<int*, int[3]>
            << std::convertible_to<void, void> << std::convertible_to<int, void>
            << std::convertible_to<void*, void*> << std::convertible_to<void*, int*>
            << std::convertible_to<int*, const void*>
            << "|st=" << (std::convertible_to<int, double> == (std::is_convertible_v<int, double> && requires { static_cast<double>(std::declval<int>()); }))
            << (std::convertible_to<int, Exp> == (std::is_convertible_v<int, Exp> && requires { static_cast<Exp>(std::declval<int>()); }))
            << '\n';
  return 0;
}
