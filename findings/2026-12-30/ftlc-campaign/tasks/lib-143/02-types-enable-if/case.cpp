#include <type_traits>
#include <cstdio>
template <class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
int f(T x) { return (int)x + 1; }
int main() {
    std::printf("f=%d sfinae=%d\n", f(41), (int)std::is_same<std::enable_if<true, int>::type, int>::value);
    return 0;
}
