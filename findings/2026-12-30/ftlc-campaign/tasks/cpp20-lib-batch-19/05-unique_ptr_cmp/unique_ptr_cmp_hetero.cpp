// 05-unique_ptr_cmp — negative probe: heterogeneous comparisons across distinct pointer types
// ISO [unique.ptr.special]/3 (operator==: x.get() == y.get(), ill-formed for int* vs long*)
// and /5 (operator< Mandates: unique_ptr<T1,D1>::pointer implicitly convertible to CT),
// /11 (operator<=> requires three_way_comparable_with<pointer,pointer>).
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <cstdio>
int main() {
    std::unique_ptr<int> a(new int(1));
    std::unique_ptr<long> c(new long(3));
    bool eq = (a == c);          // ill-formed: int* == long*
    bool lt = (a < c);           // ill-formed: common_type<int*, long*> does not exist
    auto sp = (a <=> c);         // ill-formed: three_way_comparable_with<int*, long*> is false
    std::printf("%d %d %d\n", (int)eq, (int)lt, (int)(sp == 0));
}
