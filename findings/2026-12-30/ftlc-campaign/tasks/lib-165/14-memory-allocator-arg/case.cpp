#include <memory>
#include <vector>
#include <cstdio>
struct X {
    typedef int value_type;
    X(std::allocator_arg_t, const std::allocator<int>& a) : n(1) { (void)a; }
    X(std::allocator_arg_t, const std::allocator<int>&, const X& o) : n(o.n) {}
    int n;
};
int main() {
    std::allocator<int> a;
    X x(std::allocator_arg, a);
    X y(std::allocator_arg, a, x);
    std::printf("n=%d same=%d\n", y.n, (int)(&std::allocator_arg != 0));
    return 0;
}
