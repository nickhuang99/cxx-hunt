// P2334R1: #elifdef and #elifndef (C++23)
// Why: `#elif defined(X)` was the only way to write a chained conditional on
// macro presence; #ifdef/#ifndef existed but had no #elif counterparts.
// C++23 adds #elifdef NAME and #elifndef NAME.
// Also: '#elifdef' after '#else' is ill-formed (structural error).
#include <cstdio>

#define FEATURE_A 1
// FEATURE_B is not defined

int main() {
#if 0
    int r = 0;
#elifdef FEATURE_A
    int r = 1;          // taken
#elifdef FEATURE_B
    int r = 2;
#else
    int r = 3;
#endif

#if 0
    int q = 0;
#elifndef FEATURE_B
    int q = 10;         // taken (FEATURE_B undefined)
#elifndef FEATURE_A
    int q = 20;
#else
    int q = 30;
#endif

    std::printf("r=%d q=%d\n", r, q);
    return 0;
}
