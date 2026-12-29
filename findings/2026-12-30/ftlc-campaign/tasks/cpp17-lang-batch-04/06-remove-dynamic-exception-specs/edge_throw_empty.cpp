// boundary probe: is `void f() throw();` (no dynamic spec, deprecated in C++17) still accepted under C++17?
// C++17 [except.spec]/1: exception-specification: dynamic-exception-specification | noexcept-specification
// and "the form throw() is deprecated" (C++17 kept throw() as equivalent to noexcept(true)).
#include <cstdio>

void f() throw();
void f() throw() { std::printf("throw() ok\n"); }

int main() {
    f();
    return 0;
}
