// 06-shared_ptr_cmp — negative probe: heterogeneous comparisons across distinct element types
// ISO [util.smartptr.shared.cmp]/1 (operator==: a.get() == b.get(), ill-formed for int* vs long*)
// and /3 (operator<=>: return compare_three_way()(a.get(), b.get()); int* vs long* has no common type).
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <cstdio>
int main() {
    auto a = std::make_shared<int>(1);
    auto c = std::make_shared<long>(3);
    bool eq = (a == c);          // ill-formed: int* == long*
    bool lt = (a < c);           // ill-formed (C++20: operator< comes from operator<=>)
    auto sp = (a <=> c);         // ill-formed: compare_three_way(int*, long*) does not exist
    std::printf("%d %d %d\n", (int)eq, (int)lt, (int)(sp == 0));
}
