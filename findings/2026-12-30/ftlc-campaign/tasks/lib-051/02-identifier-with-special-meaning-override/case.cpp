#include <iostream>
struct A { virtual ~A() {} virtual int f() { return 1; } };
struct B : A { int f() override { return 2; } };
int main() { B b; A* p = &b; std::cout << p->f() << "\n"; return 0; }
