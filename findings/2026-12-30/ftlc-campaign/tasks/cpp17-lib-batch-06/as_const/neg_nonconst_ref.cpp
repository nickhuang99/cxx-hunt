// negative probe: as_const 的 const 左值不能绑定到非 const 左值引用
#include <utility>
void take(int&) {}
int main() { int x = 1; take(std::as_const(x)); return 0; }
