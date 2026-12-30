#include <memory>
#include <tuple>
#include <utility>
#include <string>
#include <scoped_allocator>
#include <iostream>

struct Immovable {
    int v;
    explicit Immovable(int x) : v(x) {}
    Immovable(const Immovable&) = delete;
    Immovable& operator=(const Immovable&) = delete;
};

int main() {
    // P0475R1: pair's piecewise constructor must not require the element to be copyable
    std::pair<Immovable, Immovable> p(std::piecewise_construct,
                                      std::forward_as_tuple(1),
                                      std::forward_as_tuple(2));
    std::cout << p.first.v << " " << p.second.v << "\n";

    // through scoped_allocator_adaptor::construct(pair*, piecewise_construct_t, tuple, tuple)
    using SA = std::scoped_allocator_adaptor<std::allocator<std::pair<Immovable,Immovable>>>;
    SA sa;
    std::pair<Immovable, Immovable>* raw = sa.allocate(1);
    sa.construct(raw, std::piecewise_construct, std::forward_as_tuple(3), std::forward_as_tuple(4));
    std::cout << raw->first.v << " " << raw->second.v << "\n";
    sa.destroy(raw);
    sa.deallocate(raw, 1);

    // tuple-valued pair with a move-only element still works
    std::pair<std::unique_ptr<int>, std::string> q(std::piecewise_construct,
        std::forward_as_tuple(new int(5)), std::forward_as_tuple("hi"));
    std::cout << *q.first << " " << q.second << "\n";
    return 0;
}
