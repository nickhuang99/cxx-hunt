#include <type_traits>
#include <cstdio>
template<class T> typename std::enable_if<std::is_integral<T>::value, int>::type f(T x) { return (int)x + 1; }
int main() {
    typedef std::integral_constant<int, 3> C;
    typedef std::decay<const int&>::type D;
    std::printf("c=%d d_is_int=%d f=%d cond=%d\n", C::value, (int)std::is_same<D, int>::value,
                f(41), (int)std::conditional<true, int, long>::type(1) == 1);
    return 0;
}
