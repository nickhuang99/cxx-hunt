#include <atomic>
#include <cstdio>
#include <cstring>
struct X { char a; int b; };
int main() {
    alignas(std::atomic_ref<X>::required_alignment) X a;
    X e, d;
    std::memset(&a, 1, sizeof a); std::memset(&e, 2, sizeof e); std::memset(&d, 0, sizeof d);
    a.a = e.a = 3; a.b = e.b = 4; d.a = 5; d.b = 6;
    std::atomic_ref<X> r(a);
    bool ok = r.compare_exchange_strong(e, d);
    X v = r.load();
    std::printf("%d %d %d\n", ok, v.a, v.b);
}
