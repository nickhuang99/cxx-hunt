struct B { virtual void f() noexcept {} };
struct D : B { void f() override {} };       // looser exception spec: ill-formed
int main(){ D d; return 0; }
