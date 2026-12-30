// control probe: protected member of a USER-DEFINED class IS rejected by ftlc
struct A { protected: void f() {} };
int main() { A a; a.f(); return 0; }
