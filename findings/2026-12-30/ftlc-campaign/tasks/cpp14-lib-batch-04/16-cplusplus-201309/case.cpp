// 16 __cplusplus == 201309L (C++14 mode, SD-6 FTM table compiler support/14)
#include <cstdio>
#include <version>

int main() {
    // '201309L' in the feature list is the FTM value date of the three C++14 FTMs stamped 201309L
    // (__cpp_sized_deallocation, __cpp_lib_complex_udls, __cpp_lib_is_null_pointer).
    long cp = (long)__cplusplus;
    std::printf("cplusplus=%ld is14=%d sized=%ld cplx=%ld nullp=%ld\n",
                cp, int(cp == 201309L),
                (long)__cpp_sized_deallocation, (long)__cpp_lib_complex_udls,
                (long)__cpp_lib_is_null_pointer);
    return 0;
}
