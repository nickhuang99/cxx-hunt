// merge (unordered_multiset, cppreference "unordered_multiset::merge"): lvalue and rvalue
// source overloads, duplicates both ways, self-merge no-op, references stay valid.
#include <cstdio>
#include <unordered_set>
int main() {
    std::unordered_multiset<int> a{1, 1, 2};
    std::unordered_multiset<int> b{1, 2, 2, 3};
    const int* pb = &*b.find(3);
    a.merge(b);                       // every element of b is spliced: b -> empty
    printf("a=%zu b=%zu a1=%zu a2=%zu a3=%zu refok=%d\n", a.size(), b.size(), a.count(1), a.count(2), a.count(3), (int)*pb);
    std::unordered_multiset<int> c{7, 7};
    a.merge(std::move(c));
    printf("rv a=%zu c=%zu a7=%zu\n", a.size(), c.size(), a.count(7));
    a.merge(a);                       // self: no-op ([unordered.multiset.merge])
    printf("self a=%zu\n", a.size());
    return 0;
}
