#include <functional>
#include <type_traits>
#include <cassert>
#include <iostream>

// cppreference example (utility/functional/unwrap_reference.html), verbatim checks
static_assert(std::is_same_v<std::unwrap_reference_t<int>, int>);
static_assert(std::is_same_v<std::unwrap_reference_t<const int>, const int>);
static_assert(std::is_same_v<std::unwrap_reference_t<int&>, int&>);
static_assert(std::is_same_v<std::unwrap_reference_t<int&&>, int&&>);
static_assert(std::is_same_v<std::unwrap_reference_t<int*>, int*>);
static_assert(std::is_same_v<std::unwrap_reference_t<std::reference_wrapper<int>>, int&>);
static_assert(std::is_same_v<std::unwrap_reference_t<std::reference_wrapper<int&>>, int&>);
static_assert(std::is_same_v<std::unwrap_ref_decay_t<int>, int>);
static_assert(std::is_same_v<std::unwrap_ref_decay_t<const int>, int>);
static_assert(std::is_same_v<std::unwrap_ref_decay_t<const int&>, int>);
static_assert(std::is_same_v<std::unwrap_ref_decay_t<std::reference_wrapper<int&&>>, int&>);
// unwrap_reference does NOT decay: a const reference_wrapper stays unwrapped unchanged
static_assert(std::is_same_v<std::unwrap_reference_t<const std::reference_wrapper<int>&>, const std::reference_wrapper<int>&>);

int main() {
    auto reset = []<typename T>(T&& z) {
        decltype(auto) r = std::unwrap_reference_t<T>(z);
        std::cout << "r: " << r << '\n';
        r = 0;
    };
    int x = 1;
    reset(x);
    assert(x == 0);
    int y = 2;
    reset(std::ref(y));
    assert(y == 0);
#ifdef __cpp_lib_unwrap_ref
    std::cout << __cpp_lib_unwrap_ref << "\n";
#else
    std::cout << "no_macro\n";
#endif
    return 0;
}
