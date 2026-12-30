// same rule with a USER class (no library involved): ftlc also accepts this
struct B { protected: void f() {} };
struct D : B { void g(B& o) { static_cast<B&>(o).f(); } };
int main() { B b; D d; d.g(b); return 0; }
