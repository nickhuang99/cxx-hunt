// std::uninitialized_value_construct_n (C++17)。
#include <memory>
#include <cstdio>

struct D { int x; };

int main() {
    alignas(D) unsigned char buf[sizeof(D)*4];
    D* d = reinterpret_cast<D*>(buf);
    D* end = std::uninitialized_value_construct_n(d, 4);
    int sum = 0;
    for (int i = 0; i < 4; ++i) sum += d[i].x;
    std::printf("count=%d sum=%d\n", (int)(end - d), sum);
    std::destroy(d, end);
    D* e0 = std::uninitialized_value_construct_n(d, 0);
    std::printf("zero=%d\n", (int)(e0 - d));
    return 0;
}
