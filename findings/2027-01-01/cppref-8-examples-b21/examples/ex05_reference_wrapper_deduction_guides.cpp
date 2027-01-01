#include <functional>
#include <iostream>
#include <type_traits>

int main()
{
    int x = 42;
    std::reference_wrapper rw = x;           // guide: reference_wrapper(T&) -> reference_wrapper<T>
    static_assert(std::is_same_v<decltype(rw), std::reference_wrapper<int>>);

    rw.get() = 7;
    std::cout << "x after rw.get() = 7: " << x << '\n';
}
