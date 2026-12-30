#include <functional>
#include <cstdio>
int sq(int x) { return x * x; }
int main() {
    std::function_ref<int(int)> r = sq;
    std::function_ref<int(int)> r2 = r;
    std::printf("call=%d copy=%d\n", r(7), r2(3));
    return 0;
}
