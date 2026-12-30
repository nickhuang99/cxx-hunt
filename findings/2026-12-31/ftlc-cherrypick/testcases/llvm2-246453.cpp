struct S;
constexpr void del(S* p) { delete p; }   // S incomplete at the point of deletion
struct S { constexpr ~S() {} };          // complete class: user-provided => non-trivial dtor
constexpr bool f() { S* p = new S; del(p); return true; }
static_assert(f());

int main() {}
