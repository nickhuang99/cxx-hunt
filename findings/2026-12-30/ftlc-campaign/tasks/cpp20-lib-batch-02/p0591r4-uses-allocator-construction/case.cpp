#include <memory>
#include <tuple>
#include <utility>
#include <string>
#include <iostream>

struct UsesAlloc {
    using allocator_type = std::allocator<int>;
    const std::allocator<int>* a = nullptr;
    int v;
    UsesAlloc(std::allocator_arg_t, const allocator_type& al, int x) : a(&al), v(x) {}
    UsesAlloc(int x) : v(x) {}
};

int main() {
    std::allocator<int> alloc;
    auto args = std::uses_allocator_construction_args<UsesAlloc>(alloc, 7);
    std::cout << "arity=" << std::tuple_size_v<decltype(args)> << " ";
    auto ctor = [&](auto&&... as) -> UsesAlloc { return UsesAlloc(as...); };
    UsesAlloc t = std::apply(ctor, args);
    std::cout << "tuple_v=" << t.v << " used_alloc=" << (t.a != nullptr) << " ";

    UsesAlloc p = std::make_obj_using_allocator<UsesAlloc>(alloc, 9);
    std::cout << "make=" << p.v << "," << (p.a != nullptr) << " ";

    alignas(UsesAlloc) unsigned char buf[sizeof(UsesAlloc)];
    UsesAlloc* q = std::uninitialized_construct_using_allocator(reinterpret_cast<UsesAlloc*>(buf), alloc, 11);
    std::cout << "uninit=" << q->v << "," << (q->a != nullptr) << " ";

    auto pr = std::make_obj_using_allocator<std::pair<int, std::string>>(alloc, 3, "xy");
    std::cout << "pair=" << pr.first << "," << pr.second << "\n";
    return 0;
}
