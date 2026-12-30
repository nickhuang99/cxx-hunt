#include <type_traits>
#include <cstdio>

struct Base {};
struct Open : Base {};
struct Fin final : Base {};
union U { int i; };
union UFin final { int i; };
class FinalCls final {};

int main() {
    std::printf("open=%d fin=%d base=%d int=%d u=%d ufin=%d FinalCls=%d finptr=%d\n",
        int(std::is_final<Open>::value),
        int(std::is_final<Fin>::value),
        int(std::is_final<Base>::value),
        int(std::is_final<int>::value),
        int(std::is_final<U>::value),
        int(std::is_final<UFin>::value),
        int(std::is_final<FinalCls>::value),
        int(std::is_final<Fin*>::value));
    static_assert(std::is_final<Fin>::value, "final class");
    static_assert(!std::is_final<Open>::value, "non-final class");
    static_assert(std::is_final<UFin>::value, "final union");
    static_assert(!std::is_final<int>::value, "scalar is not final");
    static_assert(!std::is_final<Fin&>::value, "reference is not final");
#ifdef __cpp_lib_is_final
    std::printf("ftm=%ldL\n", (long)__cpp_lib_is_final);
#else
    std::printf("ftm=absent\n");
#endif
    return 0;
}
