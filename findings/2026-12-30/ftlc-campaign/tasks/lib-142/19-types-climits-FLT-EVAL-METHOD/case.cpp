#include <cfloat>
#include <cstdio>
int main() {
    std::printf("known=%d\n", (int)(FLT_EVAL_METHOD == 0 || FLT_EVAL_METHOD == 1 || FLT_EVAL_METHOD == 2 || FLT_EVAL_METHOD == -1));
    std::printf("radix=%d\n", (int)(FLT_RADIX == 2));
    return 0;
}
