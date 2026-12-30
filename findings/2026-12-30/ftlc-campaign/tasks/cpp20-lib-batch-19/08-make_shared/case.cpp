// 08-make_shared — make_shared / make_shared_for_overwrite  (P1969R0 / P1970R2)
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <cstdio>
#include <cstdio>
#include <type_traits>
int main() {
    auto a = std::make_shared<int>(5);
    auto b = std::make_shared<int[]>(3);
    b[0]=1; b[2]=3;
    auto c = std::make_shared<int>(int(7));
    std::printf("%d %d %d %d use=%d\n", *a, b[0], b[2], *c, (int)a.use_count());
    auto e = std::make_shared_for_overwrite<int>();
    *e = 9;
    auto f = std::make_shared_for_overwrite<int[]>(2);
    f[0] = 4;
    std::shared_ptr<int[]> f2 = std::make_shared_for_overwrite<int[]>(2);
    f2[1] = 5;
    std::printf("ow=%d %d %d type=%d\n", *e, f[0], f2[1], (int)std::is_same_v<decltype(f2), std::shared_ptr<int[]>>);
#ifdef __cpp_lib_shared_ptr_arrays
    std::fprintf(stderr, "arr_ftm=%ld\n", (long)__cpp_lib_shared_ptr_arrays);
#else
    std::fprintf(stderr, "arr_ftm=none\n");
#endif
}
