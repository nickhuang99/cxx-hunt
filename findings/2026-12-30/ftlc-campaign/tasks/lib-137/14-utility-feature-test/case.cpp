#include <version>
#include <cstdio>
int main() {
#ifdef __cpp_lib_concepts
    std::printf("concepts=defined\n");
#else
    std::printf("concepts=missing\n");
#endif
#ifdef __cpp_lib_ranges
    std::printf("ranges=defined\n");
#else
    std::printf("ranges=missing\n");
#endif
    std::printf("cplusplus_ge_20=%d\n", (int)(__cplusplus >= 202002L));
    return 0;
}
