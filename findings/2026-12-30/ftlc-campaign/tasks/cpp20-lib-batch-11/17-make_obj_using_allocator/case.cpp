// 17-make_obj_using_allocator — std::make_obj_using_allocator (C++20, P0591R4)
// Why: single call that builds an object T using uses-allocator construction
// (equivalent to make_from_tuple<T>(uses_allocator_construction_args<T>(...))).
#include <memory>
#include <cstdio>
#include <string>
#include <utility>
#include <scoped_allocator>
#include <vector>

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

struct Plain {
    int v;
    explicit constexpr Plain(int x) : v(x) {}
};

int main() {
    Alloc al;
    auto l = std::make_obj_using_allocator<Leading>(al, 4);
    std::printf("leading v=%d\n", l.v);
    auto t = std::make_obj_using_allocator<Trailing>(al, std::string("hi"));
    std::printf("trailing s=%s\n", t.s.c_str());
    auto p = std::make_obj_using_allocator<Plain>(al, 6);
    std::printf("plain v=%d\n", p.v);
    // constexpr
    constexpr int c = [] {
        Alloc a;
        auto x = std::make_obj_using_allocator<Plain>(a, 11);
        return x.v;
    }();
    static_assert(c == 11);
    std::printf("ce=%d\n", c);
    // pair
    auto pr = std::make_obj_using_allocator<std::pair<Leading, Plain>>(
        al, std::piecewise_construct, std::forward_as_tuple(1), std::forward_as_tuple(2));
    std::printf("pair %d %d\n", pr.first.v, pr.second.v);
    // canonical consumer: scoped_allocator_adaptor allocator propagation (P0591R4)
    std::scoped_allocator_adaptor<std::allocator<std::string>> sa;
    auto sv = std::make_obj_using_allocator<std::string>(sa, "hi");
    std::printf("scoped=%s\n", sv.c_str());
    std::vector<std::string, std::scoped_allocator_adaptor<std::allocator<std::string>>> vs{sa};
    vs.emplace_back("vec");
    std::printf("vec=%s\n", vs[0].c_str());
}
