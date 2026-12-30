// 18-uninitialized_construct_using_allocator — (C++20, P0591R4)
// Why: construct an object T in raw memory p using uses-allocator construction;
// returns p. Used by allocate_shared / scoped_allocator for in-place construction.
#include <memory>
#include <cstdio>
#include <string>
#include <utility>
#include <scoped_allocator>

using Alloc = std::allocator<char>;

struct Leading {
    using allocator_type = Alloc;
    Alloc a;
    int v;
    Leading(std::allocator_arg_t, const Alloc& al, int x) : a(al), v(x) {}
};

struct Trailing {
    using allocator_type = Alloc;
    Alloc a;
    std::string s;
    Trailing(std::string x, const Alloc& al) : a(al), s(std::move(x)) {}
};

int main() {
    Alloc al;
    alignas(Leading) unsigned char b1[sizeof(Leading)];
    Leading* p1 = std::uninitialized_construct_using_allocator(
        reinterpret_cast<Leading*>(b1), al, 8);
    std::printf("leading same=%d v=%d\n", (int)(p1 == reinterpret_cast<Leading*>(b1)), p1->v);
    std::destroy_at(p1);

    alignas(Trailing) unsigned char b2[sizeof(Trailing)];
    Trailing* p2 = std::uninitialized_construct_using_allocator(
        reinterpret_cast<Trailing*>(b2), al, std::string("abc"));
    std::printf("trailing same=%d s=%s\n", (int)(p2 == reinterpret_cast<Trailing*>(b2)), p2->s.c_str());
    std::destroy_at(p2);

    // constexpr (C++20: P0591R4 makes it constexpr): evaluate at compile time
    // using a constexpr-friendly object and a local array in the constant expression.
    auto ce = []() constexpr {
        struct P { int v; constexpr P() : v(0) {} explicit constexpr P(int x) : v(x) {} };
        Alloc a;
        P slot[1];
        // overwrite the live slot in constant evaluation: placement-new over an existing
        // object is legal in a constant expression (transparently replacing)
        P* q = std::uninitialized_construct_using_allocator(&slot[0], a, 3);
        int r = q->v;
        return r;
    };
    static_assert(ce() == 3);
    std::printf("ce=%d\n", ce());
    // canonical consumer: scoped_allocator_adaptor into raw storage (P0591R4)
    std::scoped_allocator_adaptor<std::allocator<std::string>> sa;
    alignas(std::string) unsigned char b3[sizeof(std::string)];
    std::string* p3 = std::uninitialized_construct_using_allocator(
        reinterpret_cast<std::string*>(b3), sa, "hi");
    std::printf("scoped=%s\n", p3->c_str());
    std::destroy_at(p3);
}
