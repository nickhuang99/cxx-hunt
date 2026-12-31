#include <type_traits>
#include <cstdio>
int main() {
    typedef std::remove_reference<const int&>::type A;
    typedef std::remove_const<const int>::type B;
    std::printf("a_is_const_int=%d b_is_int=%d\n",
                (int)std::is_same<A, const int>::value,
                (int)std::is_same<B, int>::value);
    return 0;
}
