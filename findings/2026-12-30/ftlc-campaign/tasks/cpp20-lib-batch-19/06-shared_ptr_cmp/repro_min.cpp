// Minimal repro: shared_ptr<int> vs shared_ptr<long> comparison accepted by ftlc, rejected by gcc/clang
// ISO C++20 [util.smartptr.shared.cmp]/1 (operator==: a.get() == b.get(), ill-formed for int* vs long*)
// /3 (operator<=>: compare_three_way()(a.get(), b.get()) needs common type).
// -std=c++20 -O0
#include <memory>
int main() {
    auto a = std::make_shared<int>(1);
    auto c = std::make_shared<long>(3);
    return (int)(a == c);
}
