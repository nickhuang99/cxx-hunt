#include <type_traits>
#include <string>
#include <string_view>
#include <iostream>

struct WithDtor { WithDtor(int) {} };
struct NoDtor { NoDtor() = default; NoDtor(int) {} ~NoDtor() = delete; };
class PrivDtor { public: PrivDtor(int) {} private: ~PrivDtor() {} };
struct To { To(int) {} };
struct Conv { operator To() { return To(1); } };

int main() {
    // P0758R1: destruction of the conversion result is part of the conversion,
    // so a type whose destructor is deleted/inaccessible is NOT convertible-to.
    std::cout << std::is_convertible_v<int, WithDtor>
              << std::is_convertible_v<int, NoDtor>
              << std::is_convertible_v<int, PrivDtor>
              << std::is_convertible_v<int, To>
              << std::is_convertible_v<Conv, To> << "\n";
    // the classic checks from the cppreference example
    struct A {}; struct B : public A {}; struct C {};
    std::cout << std::is_convertible_v<B*, A*> << std::is_convertible_v<A*, B*>
              << std::is_convertible_v<C*, B*>
              << std::is_convertible_v<std::string, std::string_view>
              << std::is_convertible_v<std::string_view, std::string> << "\n";
#ifndef __cpp_lib_is_nothrow_convertible
    std::cout << "no_macro\n";
#else
    std::cout << __cpp_lib_is_nothrow_convertible << "\n";
#endif
    return 0;
}
