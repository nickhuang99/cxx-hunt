#include <typeinfo>
struct A { virtual ~A() {} };
constexpr int f() { A* p = nullptr; return typeid(*p) == typeid(A) ? 1 : 0; }
int main() { constexpr int x = f(); return x; }
