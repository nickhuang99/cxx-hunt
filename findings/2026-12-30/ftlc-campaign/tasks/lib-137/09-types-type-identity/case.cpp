#include <type_traits>
#include <cstdio>
template <class T> T pick(std::type_identity_t<T> x) { return x; }
int main() {
    int v = pick<int>(3.9);   // non-deduced context: 3.9 converts to int
    std::printf("v=%d same=%d\n", v, (int)std::is_same_v<std::type_identity_t<int>, int>);
    return 0;
}
