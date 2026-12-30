#include <memory>
#include <cstdio>
int main() {
    std::allocation_result<int*> r;
    r.ptr = nullptr; r.count = 0;
    std::allocation_result<int*> r2 = r;
    std::printf("ptr_null=%d count=%d\n", (int)(r2.ptr == nullptr), (int)r2.count);
    return 0;
}
