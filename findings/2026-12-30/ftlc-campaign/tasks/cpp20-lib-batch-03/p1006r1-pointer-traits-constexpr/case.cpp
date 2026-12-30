// P1006R1 — constexpr in std::pointer_traits
#include <cstdio>
#include <memory>
#include <type_traits>

struct Dummy { int x; };

// pointer_traits is constexpr-friendly: pointer_to (via a fake pointer), and pointer_traits<T*>
int main() {
    int arr[3] = {10, 20, 30};
    int* p = arr;
    int* q = std::pointer_traits<int*>::pointer_to(arr[1]);
    constexpr std::size_t d = std::pointer_traits<int*>::difference_type{};
    static_assert(std::is_same_v<std::pointer_traits<int*>::element_type, int>);
    static_assert(std::is_same_v<std::pointer_traits<int*>::difference_type, std::ptrdiff_t>);
    // constexpr evaluation of pointer_traits<T*>::pointer_to on a static object
    static int g = 7;
    constexpr int* gp = std::pointer_traits<int*>::pointer_to(g);
    static_assert(gp == &g);
    std::printf("q=%d gp=%d d=%zu\n", *q, *gp, d);
    return 0;
}
