#include <typeinfo>
// typeid applied to a polymorphic glvalue (null) in constant expression
struct A { virtual ~A() {} };
constexpr int f() { A* p = nullptr; return typeid(*p) == typeid(A); }
int main() { constexpr int x = f(); return x; }
