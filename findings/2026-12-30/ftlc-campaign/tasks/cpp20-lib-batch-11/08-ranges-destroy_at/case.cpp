// 08-ranges-destroy_at — std::ranges::destroy_at (C++20, P0896R4)
// Why: constrained constexpr-friendly destroy_at; ranges::destroy_at is
// constexpr since C++20 (std::destroy_at is not in C++20).
#include <memory>
#include <cstdio>
#include <new>

struct D {
    static inline int alive = 0;
    int v;
    explicit D(int x) : v(x) { ++alive; }
    ~D() { --alive; }
};

struct Triv { int x; };  // trivial destructor: destroy_at is a no-op

int main() {
    alignas(D) unsigned char buf[2 * sizeof(D)];
    D* p = reinterpret_cast<D*>(buf);
    std::ranges::construct_at(p, 1);
    std::ranges::construct_at(p + 1, 2);
    std::ranges::destroy_at(p);
    std::printf("alive1=%d\n", D::alive);
    std::ranges::destroy_at(p + 1);
    std::printf("alive2=%d\n", D::alive);
    // trivial type: no-op, still compiles
    Triv t{5};
    std::ranges::destroy_at(&t);
    std::printf("triv=%d\n", t.x);
    // array form: ranges::destroy_at on T[N] destroys elements in order
    alignas(D) unsigned char abuf[2 * sizeof(D)];
    D* arr = reinterpret_cast<D*>(abuf);
    std::construct_at(arr, 7);
    std::construct_at(arr + 1, 8);
    int before = D::alive;
    std::ranges::destroy_at(reinterpret_cast<D(*)[2]>(abuf));
    std::printf("arr_before=%d after=%d\n", before, D::alive);
    (void)0;
}
