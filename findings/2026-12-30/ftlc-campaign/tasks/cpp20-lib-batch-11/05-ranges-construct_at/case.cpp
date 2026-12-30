// 05-ranges-construct_at — std::ranges::construct_at (C++20, P0896R4)
// Same as std::construct_at but constrained: requires a location that points to
// uninitialized storage of a non-array object type (takes T*, not array type).
#include <memory>
#include <cstdio>
#include <string>
#include <type_traits>

struct P { int a, b; constexpr P() : a(0), b(0) {} constexpr P(int x, int y) : a(x), b(y) {} };

constexpr int ce() {
    P s[1] = {{0, 0}};
    P* q = std::ranges::construct_at(&s[0], 4, 2);
    return q->a * 10 + q->b;
}
static_assert(ce() == 42);
static_assert(std::is_same_v<
    decltype(std::ranges::construct_at(std::declval<P*>(), 1, 2)), P*>);

int main() {
    std::printf("ce=%d\n", ce());
    alignas(std::string) unsigned char buf[sizeof(std::string)];
    std::string* sp = std::ranges::construct_at(reinterpret_cast<std::string*>(buf), "ranges_construct_at");
    std::printf("s=%s size=%zu\n", sp->c_str(), sp->size());
    std::printf("same_ptr=%d\n", (int)(sp == reinterpret_cast<std::string*>(buf)));
    std::destroy_at(sp);
    // boundary: default-construct (zero args) at a fresh location
    alignas(P) unsigned char pbuf[sizeof(P)];
    P* np = std::ranges::construct_at(reinterpret_cast<P*>(pbuf));
    std::printf("def=%d,%d\n", np->a, np->b);
}
