// using D (deleted destructor) is ill-formed
struct B { virtual ~B() noexcept(true) {} };
struct D : B { ~D() noexcept(false) = default; };
int main() { D d; (void)d; return 0; }
