// 01-construct_at — std::construct_at (C++20, P0784R7 constexpr; P1331R2)
// Why: constexpr-friendly object creation in raw/uninitialized storage (P0784R7).
#include <memory>
#include <cstdio>
#include <string>
#include <type_traits>

struct P { int a, b; constexpr P() : a(0), b(0) {} constexpr P(int x, int y) : a(x), b(y) {} };

struct D {
    static inline int alive = 0;
    int v;
    explicit D(int x) : v(x) { ++alive; }
    ~D() { --alive; }
};

constexpr int ce() {
    P s[1] = {{0, 0}};
    P* q = std::construct_at(&s[0], 3, 4);
    return q->a * 10 + q->b + (q == &s[0] ? 1 : 0);
}
static_assert(ce() == 35);
static_assert(std::is_same_v<decltype(std::construct_at(std::declval<P*>(), 1, 2)), P*>);

int main() {
    std::printf("ce=%d\n", ce());
    alignas(D) unsigned char buf[sizeof(D)];
    D* d = std::construct_at(reinterpret_cast<D*>(buf), 7);
    std::printf("alive=%d v=%d\n", D::alive, d->v);
    std::destroy_at(d);
    std::printf("alive_after=%d\n", D::alive);
    // boundary: array form (T = Q[1]): new (loc) Q[1]() default-constructs the element
    alignas(P) unsigned char abuf[sizeof(P)];
    P (*pa)[1] = std::construct_at(reinterpret_cast<P(*)[1]>(abuf));
    std::printf("arr_ok=%d arr=%d %d\n", (int)((void*)pa == (void*)abuf), (*pa)[0].a, (*pa)[0].b);
    // std::string round-trip (non-trivial, heap)
    alignas(std::string) unsigned char sbuf[sizeof(std::string)];
    std::string* sp = std::construct_at(reinterpret_cast<std::string*>(sbuf), "construct_at");
    std::printf("str=%s len=%zu\n", sp->c_str(), sp->size());
    std::destroy_at(sp);
}
