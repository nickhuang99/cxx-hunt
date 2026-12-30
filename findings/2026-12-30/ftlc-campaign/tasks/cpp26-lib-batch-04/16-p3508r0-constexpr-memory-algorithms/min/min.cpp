#include <memory>
constexpr int f() { int a[2] = {1, 2}, b[2]; std::uninitialized_copy(a, a + 2, b); return b[0] + b[1]; }
static_assert(f() == 3);
int main() {}
