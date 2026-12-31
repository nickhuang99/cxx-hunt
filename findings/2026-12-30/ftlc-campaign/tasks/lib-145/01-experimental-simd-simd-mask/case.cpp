#include <cstdio>
int main() {
#ifdef __cpp_lib_experimental_simd
    std::printf("simd=defined\n");
#else
    std::printf("simd=missing\n");
#endif
    return 0;
}
