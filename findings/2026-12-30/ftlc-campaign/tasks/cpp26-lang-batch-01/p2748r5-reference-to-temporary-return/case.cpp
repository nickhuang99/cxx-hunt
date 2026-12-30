#include <cstdio>
// P2748R5: a return statement binding a returned reference to a temporary is ill-formed (since C++26).
static const int k = 7;
const int& good() { return k; }
int&& good_rref() { static int v = 3; return static_cast<int&&>(v); }
int main() {
    printf("%d %d\n", good(), good_rref());
    return (good() == 7 && good_rref() == 3) ? 0 : 1;
}
