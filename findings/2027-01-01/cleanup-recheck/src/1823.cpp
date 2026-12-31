struct A { consteval A() = default; private: int *m; };
void f() { A a; }
int main() { f(); }
