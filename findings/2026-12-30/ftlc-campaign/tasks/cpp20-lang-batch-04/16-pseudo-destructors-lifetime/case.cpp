// P0593R6 DR98: Pseudo-destructors end object lifetimes
// Implicit object creation in malloc / memcpy / char-array storage; pseudo-destructor calls end lifetime.
#include <cstdio>
#include <cstdlib>
#include <new>
#include <cstring>
struct S { int x; S(int v) : x(v) {} ~S() { printf("dtor %d\n", x); } };
int main() {
    void* mem = std::malloc(sizeof(S));
    S* p = new (mem) S(7);         // placement new
    std::printf("x=%d\n", p->x);
    p->~S();                       // pseudo-destructor call
    // P0593: implicit object creation via malloc/operator new provides an object of implicit-lifetime type
    int* q = static_cast<int*>(std::malloc(sizeof(int)));
    *q = 5;                        // implicit creation of int in allocated storage
    std::printf("q=%d\n", *q);
    std::free(q); std::free(mem);
    return 0;
}
