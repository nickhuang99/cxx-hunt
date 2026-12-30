#include <iostream>
struct A { virtual ~A() {} virtual void f() { std::cout << "A\n"; } };
struct B : A { void f() final { std::cout << "B\n"; } };
int main() { B b; A* p = &b; p->f(); return 0; }
