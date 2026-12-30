// P0137R1 — std::launder (C++17), CWG 1776 replacement of class objects with reference members
#include <new>
#include <cstdio>
#include <cstring>

struct X { const int n; };
struct Ref { int& r; };
struct Base { int b; };
struct Derived : Base { int d; };

int main() {
    // 1. launder a const member after placement-new on the same storage
    alignas(X) unsigned char buf[sizeof(X)];
    X* p = new (buf) X{1};
    p->~X();
    X* q = new (buf) X{2};
    std::printf("%d %d\n", p->n, q->n);
    const int* nptr = std::launder(&q->n);     // const member, same address
    std::printf("%d\n", *nptr);

    // 2. launder a class with a reference member (CWG 1776)
    int a = 10, b = 20;
    alignas(Ref) unsigned char rbuf[sizeof(Ref)];
    Ref* rp = new (rbuf) Ref{a};
    std::printf("%d\n", rp->r);
    rp->~Ref();
    Ref* rq = new (rbuf) Ref{b};
    std::printf("%d\n", std::launder(rq)->r);

    // 3. reaching a base subobject after replacement
    alignas(Derived) unsigned char dbuf[sizeof(Derived)];
    Derived* d1 = new (dbuf) Derived{};
    d1->b = 1; d1->d = 2;
    d1->~Derived();
    Derived* d2 = new (dbuf) Derived{};
    Base* bp = std::launder(reinterpret_cast<Derived*>(dbuf));
    std::printf("%d %d\n", bp->b, std::launder(d2)->d);

    // 4. launder on a non-object pointer is an identity in practice (value preserved)
    int arr[4] = {0, 1, 2, 3};
    int* ap = std::launder(&arr[2]);
    std::printf("%d %d\n", *ap, (int)(ap == &arr[2]));
    return 0;
}
