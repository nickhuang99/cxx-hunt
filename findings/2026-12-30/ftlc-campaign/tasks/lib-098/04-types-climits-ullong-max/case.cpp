#include <climits>
#include <cstdio>
int main() {
    std::printf("ullong_gt_0=%d wide=%d\n", (int)(ULLONG_MAX > 0), (int)(ULLONG_MAX >= 0xFFFFFFFFul));
    return 0;
}
