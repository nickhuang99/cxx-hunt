// std::unordered_multiset::merge (C++17, P0083R3)
// cppreference container/unordered_multiset/merge: template<class C2> void merge(unordered_multiset&) and (&&)
#include <cstdio>
#include <unordered_set>
int main() {
    std::unordered_multiset<int> a{1, 2};
    std::unordered_multiset<int> b{2, 2, 3};
    a.merge(b);                       // for multiset EVERY element is moved (no duplicate rejection)
    printf("a=%zu b=%zu a2=%zu a1=%zu a3=%zu\n", a.size(), b.size(), a.count(2), a.count(1), a.count(3));
    // rvalue overload
    std::unordered_multiset<int> c{9};
    a.merge(std::move(c));
    printf("after_rvalue a=%zu c=%zu a9=%zu\n", a.size(), c.size(), a.count(9));
    // self-merge must be a no-op
    a.merge(a);
    printf("self a=%zu\n", a.size());
    return 0;
}
