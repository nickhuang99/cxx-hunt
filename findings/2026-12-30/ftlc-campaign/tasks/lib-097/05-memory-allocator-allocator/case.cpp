#include <memory>
#include <cstdio>
int main() {
    std::allocator<int> a;
    int* p = a.allocate(2);
    p[0] = 5; p[1] = 6;
    int s = p[0] + p[1];
    a.deallocate(p, 2);
    std::allocator<int> b = a;
    int* q = b.allocate(1); q[0] = 7;
    int t = q[0]; b.deallocate(q, 1);
    std::printf("sum=%d t=%d eq=%d\n", s, t, (int)(a == b));
    return 0;
}
