// 16-uses_allocator_construction_args — std::uses_allocator_construction_args (C++20, P0591R4)
// Why: uniform interface that prepares the argument tuple for uses-allocator
// construction so containers (e.g. allocate_shared, scoped_allocator_adaptor) can
// construct element types whose ctor either takes (allocator_arg_t, alloc) leading
// or takes alloc trailing, or uses neither (scoped_allocator_adaptor, C++11).
#include <memory>
#include <cstdio>
#include <tuple>
#include <string>
#include <type_traits>
#include <utility>
#include <scoped_allocator>

using Alloc = std::allocator<int>;

// Uses-allocator via allocator_arg_t leading tag
struct Leading {
    using allocator_type = Alloc;
    Alloc a;
    int v;
    Leading(std::allocator_arg_t, const Alloc& al, int x) : a(al), v(x) {}
};

// Uses-allocator via trailing allocator
struct Trailing {
    using allocator_type = Alloc;
    Alloc a;
    int v;
    Trailing(int x, const Alloc& al) : a(al), v(x) {}
};

// No uses-allocator: plain ctor
struct Plain {
    int v;
    explicit Plain(int x) : v(x) {}
};

static_assert(std::uses_allocator_v<Leading, Alloc>);
static_assert(std::uses_allocator_v<Trailing, Alloc>);
static_assert(!std::uses_allocator_v<Plain, Alloc>);

int main() {
    Alloc al;
    // (1) leading-tag type: args become (allocator_arg, al, 5)
    auto t1 = std::uses_allocator_construction_args<Leading>(al, 5);
    static_assert(std::tuple_size_v<decltype(t1)> == 3);
    auto l1 = std::make_from_tuple<Leading>(t1);
    std::printf("leading v=%d\n", l1.v);

    // trailing-alloc type: args become (5, al)
    auto t2 = std::uses_allocator_construction_args<Trailing>(al, 5);
    static_assert(std::tuple_size_v<decltype(t2)> == 2);
    auto l2 = std::make_from_tuple<Trailing>(t2);
    std::printf("trailing v=%d\n", l2.v);

    // plain type: args unchanged
    auto t3 = std::uses_allocator_construction_args<Plain>(al, 9);
    static_assert(std::tuple_size_v<decltype(t3)> == 1);
    auto l3 = std::make_from_tuple<Plain>(t3);
    std::printf("plain v=%d\n", l3.v);

    // std::pair specialisation (4) — pair with uses-allocator elements
    auto tp = std::uses_allocator_construction_args<std::pair<Leading, Trailing>>(
        al, std::piecewise_construct,
        std::forward_as_tuple(1), std::forward_as_tuple(2));
    // build the pair by forwarding the tuple's pieces (piecewise_construct first)
    auto tp1 = std::get<1>(std::move(tp));
    auto tp2b = std::get<2>(std::move(tp));
    std::pair<Leading, Trailing> pr(std::piecewise_construct, std::move(tp1), std::move(tp2b));
    std::printf("pair %d %d\n", pr.first.v, pr.second.v);

    // std::pair with plain elements, non-piecewise (3-arg form from pair& / pair&&)
    std::pair<int, int> p0{3, 4};
    auto tp2 = std::uses_allocator_construction_args<std::pair<Leading, Plain>>(al, p0);
    auto u1 = std::get<1>(std::move(tp2));
    auto u2 = std::get<2>(std::move(tp2));
    std::pair<Leading, Plain> pr2(std::piecewise_construct, std::move(u1), std::move(u2));
    std::printf("pair2 %d %d\n", pr2.first.v, pr2.second.v);

    // (3) pair overload with zero args: both elements default-constructed with allocator
    struct DefLead {
        using allocator_type = Alloc;
        Alloc a; int v;
        DefLead() : v(0) {}
        DefLead(std::allocator_arg_t, const Alloc& al) : a(al), v(77) {}
    };
    auto td = std::uses_allocator_construction_args<std::pair<DefLead, DefLead>>(al);
    auto d1 = std::get<1>(std::move(td));
    auto d2 = std::get<2>(std::move(td));
    std::pair<DefLead, DefLead> pd(std::piecewise_construct, std::move(d1), std::move(d2));
    std::printf("pair_def %d %d\n", pd.first.v, pd.second.v);
    // canonical uses-allocator consumer: std::scoped_allocator_adaptor (P0591R4)
    // allocator_arg / trailing allocator propagation via uses_allocator_construction_args
    std::scoped_allocator_adaptor<std::allocator<std::string>> sa;
    auto ts = std::uses_allocator_construction_args<std::string>(sa, "hi");
    alignas(std::string) unsigned char sbuf2[sizeof(std::string)];
    std::string* sv = nullptr;
    std::apply([&](auto&&... xs) {
        sv = std::construct_at(reinterpret_cast<std::string*>(sbuf2),
                               std::forward<decltype(xs)>(xs)...);
    }, ts);
    std::printf("scoped=%s\n", sv->c_str());
    std::destroy_at(sv);
    std::printf("ok\n");
}
