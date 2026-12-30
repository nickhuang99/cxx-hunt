// 20-uses_allocator — std::uses_allocator / uses_allocator_construction_args  (P0591R4 / [allocator.uses])
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <string>
#include <tuple>
#include <vector>
#include <cstdio>
struct WithAlloc { using allocator_type = std::allocator<char>; int v; };
struct NoAlloc { int v; };
struct Trailing { using allocator_type = std::allocator<int>; int v; int a; Trailing(int vv, std::allocator<int>) : v(vv), a(1) {} };
int main() {
    std::printf("u=%d,%d,%d,%d\n", (int)std::uses_allocator<std::string, std::allocator<char>>::value,
        (int)std::uses_allocator<int, std::allocator<char>>::value,
        (int)std::uses_allocator<WithAlloc, std::allocator<char>>::value,
        (int)std::uses_allocator_v<WithAlloc, std::allocator<char>>);
    std::printf("conv=%d,%d\n", (int)std::uses_allocator_v<WithAlloc, std::allocator<std::string>>,
        (int)std::uses_allocator_v<NoAlloc, std::allocator<char>>);
    auto tup = std::uses_allocator_construction_args<std::string>(std::allocator<char>{}, "hi");
    std::string s = std::make_from_tuple<std::string>(tup);
    std::printf("s=%s\n", s.c_str());
    auto t2 = std::uses_allocator_construction_args<Trailing>(std::allocator<int>{}, 5);
    Trailing tr = std::make_from_tuple<Trailing>(t2);
    std::printf("tr=%d,%d nargs=%d\n", tr.v, tr.a, (int)std::tuple_size_v<decltype(t2)>);
    std::allocator<int> al;
    Trailing p = std::make_obj_using_allocator<Trailing>(al, 6);
    std::printf("obj=%d,%d\n", p.v, p.a);
    std::printf("pair=%d\n", (int)std::tuple_size_v<decltype(std::uses_allocator_construction_args<std::pair<int,int>>(al, 1, 2))>);
}
