// std::launder (C++17, P0137R1): pointer to object whose storage was reused by placement new
#include <new>
#include <cstdio>
struct X { const int n; int a; };
struct Y { int v; };
int main() {
    alignas(X) unsigned char buf[sizeof(X)];
    X* p = new (buf) X{1, 10};
    X* p2 = new (buf) X{2, 20};          // reuse the same storage
    X* q = std::launder(p2);              // gives a fresh pointer to the new object
    printf("n=%d a=%d same=%d\n", q->n, q->a, (int)(q == p2));
    alignas(Y) unsigned char b2[sizeof(Y)];
    Y* y = new (b2) Y{5};
    y->~Y();
    Y* z = new (b2) Y{7};
    printf("y=%d\n", std::launder(z)->v);
    return 0;
}
