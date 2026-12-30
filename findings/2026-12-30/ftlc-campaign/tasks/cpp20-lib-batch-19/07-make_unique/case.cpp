// 07-make_unique — make_unique / make_unique_for_overwrite  (P0901R0 / P1970R2)
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <cstdio>
#include <cstdio>
#include <type_traits>
int main() {
    auto a = std::make_unique<int>(5);
    auto b = std::make_unique<int[]>(3);
    b[0]=1; b[2]=3;
    auto c = std::make_unique<int>();
    auto d = std::make_unique<int[]>(2);
    std::printf("%d %d %d %d %d\n", *a, b[0], b[2], *c, d[1] == 0);
    auto e = std::make_unique_for_overwrite<int>();
    *e = 9;
    auto f = std::make_unique_for_overwrite<int[]>(4);
    f[1] = 7;
    std::printf("ow=%d %d type=%d,%d\n", *e, f[1], (int)std::is_same_v<decltype(e), std::unique_ptr<int>>, (int)std::is_same_v<decltype(f), std::unique_ptr<int[]>>);
    auto p = std::make_unique<int>(1);
    std::printf("nothrow_move=%d\n", (int)noexcept(std::unique_ptr<int>(std::move(p))));
#ifdef __cpp_lib_smart_ptr_for_overwrite
    std::fprintf(stderr, "ftm=%ld\n", (long)__cpp_lib_smart_ptr_for_overwrite);
#else
    std::fprintf(stderr, "ftm=none\n");
#endif
}
