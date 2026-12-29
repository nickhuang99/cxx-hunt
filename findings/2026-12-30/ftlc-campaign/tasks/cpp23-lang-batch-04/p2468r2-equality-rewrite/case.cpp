// P2468R2: The Equality Operator You Are Looking For
// A rewritten operator== candidate is not considered for tie-breaking if there is a
// matching operator!= (and rest of the DR rules for C++20 rewritten equality).
#include <cstdio>

struct S1 {                                       // the paper's first example (non-const members)
    bool operator==(const S1&) { return true; }
    bool operator!=(const S1&) { return false; }
};

struct S2 {                                       // only == declared: != is rewritten to reversed ==
    bool operator==(const S2&) const { return false; }
};

template <typename T>
struct Base {
    bool operator==(const T&) const { return true; }
    bool operator!=(const T&) const { return false; }
};
struct Derived : Base<Derived> {};

template <bool>
struct GenericIterator {
    using ConstIterator = GenericIterator<true>;
    using NonConstIterator = GenericIterator<false>;
    GenericIterator() = default;
    GenericIterator(const NonConstIterator&) {}
    bool operator==(ConstIterator) const { return true; }
    bool operator!=(ConstIterator) const { return false; }
};
using Iterator = GenericIterator<false>;

int main() {
    bool a = S1{} != S1{};          // picks non-rewritten operator!= -> false (pre-P2468: ambiguous)
    bool b = S2{} != S2{};          // rewritten candidate -> == -> false
    bool c = Derived{} != Derived{};// base equality must not be ambiguous -> false
    bool d = Iterator{} != Iterator{}; // implicit conversion to ConstIterator -> false
    std::printf("%d %d %d %d\n", (int)a, (int)b, (int)c, (int)d);
    return 0;
}
