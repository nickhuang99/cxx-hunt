#include <memory>
#include <cstdio>
int main() {
    std::allocation_result<int*> a;
    a.ptr = 0; a.count = 3;
    std::printf("count=%zu\n", (size_t)a.count);
    return 0;
}
