// cppreference / w/cpp/types/is_swappable — Example (draft, cxx-hunt agent)
// Design purpose: std::is_swappable_v<T> tells you whether std::swap can be called on T&.
#include <iostream>
#include <type_traits>

struct NotSwappable
{
    NotSwappable() = default;
    NotSwappable(const NotSwappable&) = delete;
    NotSwappable& operator=(const NotSwappable&) = delete;
};

int main()
{
    static_assert(std::is_swappable_v<int>);
    static_assert(std::is_swappable_with_v<int&, int&>);
    static_assert(!std::is_swappable_v<const int>);          // const cannot be swapped

    int a = 1, b = 2;
    std::swap(a, b);
    std::cout << "a=" << a << " b=" << b << '\n';
    std::cout << std::boolalpha;
    std::cout << "int swappable: " << std::is_swappable_v<int> << '\n';
    std::cout << "NotSwappable swappable: " << std::is_swappable_v<NotSwappable> << '\n';
}
