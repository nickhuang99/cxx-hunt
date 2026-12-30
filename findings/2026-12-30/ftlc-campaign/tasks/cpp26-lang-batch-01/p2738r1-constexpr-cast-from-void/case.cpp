#include <cstdio>
// P2738R1: a prvalue of type void* pointing to an object that is usable in constant expressions
// may be cast to the object's type in a constant expression.
constexpr int n = 5;
constexpr const void* vp = &n;
constexpr const int* ip = static_cast<const int*>(vp);
static_assert(*ip == 5);
int main() {
    printf("%d\n", *ip);
    return *ip == 5 ? 0 : 1;
}
