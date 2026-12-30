// negative probe: as_const 返回 const 左值引用，赋值必须被拒绝
#include <utility>
int main() { int x = 1; std::as_const(x) = 2; return 0; }
