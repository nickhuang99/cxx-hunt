#include <cfloat>
#include <cstdio>
int main() {
    std::printf("cfloat=%d\n", (int)(FLT_MAX > 0));
    std::printf("dbl_dig=%d\n", DBL_DIG);
    return 0;
}
