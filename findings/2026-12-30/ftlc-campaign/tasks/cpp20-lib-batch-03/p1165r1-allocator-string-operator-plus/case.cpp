// P1165R1 — Make stateful allocator propagation more consistent for operator+(basic_string)
// cppreference: string/basic_string/operator+ — "uses select_on_container_copy_construction
//   on the allocator for the copy path" / propagation consistency in C++20.
#include <cstdio>
#include <cstring>
#include <string>
#include <memory>

// Stateful allocator: identity id, tracks select_on_container_copy_construction calls
struct IdAlloc {
    using value_type = char;
    int id;
    int soccc_calls;
    explicit IdAlloc(int i, int* counter) : id(i), soccc_calls(0), cnt(counter) {}
    IdAlloc(const IdAlloc& o) noexcept : id(o.id), soccc_calls(0), cnt(o.cnt) {}
    IdAlloc select_on_container_copy_construction() const { if (cnt) ++*cnt; return IdAlloc(id + 100, cnt); }
    char* allocate(std::size_t n) { return static_cast<char*>(::operator new(n)); }
    void deallocate(char* p, std::size_t) { ::operator delete(p); }
    bool operator==(const IdAlloc& o) const noexcept { return id == o.id; }
    bool operator!=(const IdAlloc& o) const noexcept { return id != o.id; }
    int* cnt;
};

int main() {
    int so = 0;
    using S = std::basic_string<char, std::char_traits<char>, IdAlloc>;
    S a(IdAlloc(1, &so)); a.assign("hello");
    S b(IdAlloc(2, &so)); b.assign("world");
    S r = a + b;           // P1165R1: result uses SOCCC(rhs.get_allocator()) / lhs allocator semantics
    int so_after_plus = so;
    S c = a;               // copy ctor: SOCCC
    int so_after_copy = so;
    std::printf("r=%s alloc_id=%d so_plus=%d so_copy=%d c=%s c_alloc=%d\n",
                r.c_str(), r.get_allocator().id, so_after_plus, so_after_copy,
                c.c_str(), c.get_allocator().id);
    return 0;
}
