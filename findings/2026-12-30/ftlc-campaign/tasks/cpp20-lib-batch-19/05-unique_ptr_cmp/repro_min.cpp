// Minimal repro: unique_ptr<int> vs unique_ptr<long> comparison accepted by ftlc, rejected by gcc/clang
// ISO C++20 [unique.ptr.special]/3 (operator==), /5 (operator< Mandates: pointer convertible to CT),
// /11 (operator<=>: three_way_comparable_with<pointer,pointer>); [unique.ptr.special] requires the
// compared pointers to be comparable (int* == long* is ill-formed in C++).
// -std=c++20 -O0
#include <memory>
int main() {
    std::unique_ptr<int> a(new int(1));
    std::unique_ptr<long> c(new long(3));
    return (int)(a == c);
}
