// P1008R1 counter-example: a class with a user-declared constructor is NOT an
// aggregate in C++20, so aggregate initialization with two initializers is
// ill-formed.  All three compilers should reject this translation unit.
struct Ctor { Ctor() = default; int a, b; };
struct CtorUser { CtorUser(int) {} int a; };

int main() {
    Ctor c{1, 2};            // error: not an aggregate (user-declared ctor)
    CtorUser u{1};           // error: no matching ctor CtorUser{int}? (1 arg -> ctor ok)
    (void)c; (void)u;
    return 0;
}
