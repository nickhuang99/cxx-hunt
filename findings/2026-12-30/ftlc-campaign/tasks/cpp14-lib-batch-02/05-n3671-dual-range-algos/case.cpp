#include <algorithm>
#include <vector>
#include <list>
#include <string>
#include <cstdio>

int main() {
    std::vector<int> v1{1, 2, 3, 4, 5}, v2{1, 2, 3, 4, 5}, v3{1, 2, 9, 4, 5};
    std::list<int> l{1, 2, 3, 4, 5};

    // dual-range equal (different container types, second range end supplied)
    bool e1 = std::equal(v1.begin(), v1.end(), l.begin(), l.end());
    bool e2 = std::equal(v1.begin(), v1.end(), v3.begin(), v3.end());
    std::vector<int> sh{1, 2, 3};   // shorter second range: equal iff prefix matches
    bool e3 = std::equal(sh.begin(), sh.end(), v1.begin(), v1.end());
    bool e4 = std::equal(v1.begin(), v1.end(), sh.begin(), sh.end());

    // dual-range is_permutation
    std::list<int> perm{5, 4, 3, 2, 1};
    bool p1 = std::is_permutation(v1.begin(), v1.end(), v2.begin(), v2.end());
    bool p2 = std::is_permutation(v1.begin(), v1.end(), perm.begin(), perm.end());
    bool p3 = std::is_permutation(v1.begin(), v1.end(), v3.begin(), v3.end());
    bool p4 = std::is_permutation(sh.begin(), sh.end(), v1.begin(), v1.end());

    // dual-range mismatch
    auto m1 = std::mismatch(v1.begin(), v1.end(), v3.begin(), v3.end());
    auto m2 = std::mismatch(v1.begin(), v1.end(), sh.begin(), sh.end());

    // predicate forms
    std::vector<int> a{1, 2, 3}, b{2, 4, 6};
    bool ep = std::equal(a.begin(), a.end(), b.begin(), b.end(),
                         [](int x, int y) { return x * 2 == y; });
    auto mp = std::mismatch(a.begin(), a.end(), b.begin(), b.end(),
                            [](int x, int y) { return y == x * 2 + 1; });
    bool pp = std::is_permutation(a.begin(), a.end(), std::vector<int>{6, 4, 2}.begin(),
                                  std::vector<int>{6, 4, 2}.end());

    std::printf("e=%d%d%d%d p=%d%d%d%d m1=%ld:%d,%d m2=%ld ep=%d mp=%ld pp=%d\n",
                int(e1), int(e2), int(e3), int(e4), int(p1), int(p2), int(p3), int(p4),
                (long)(m1.first - v1.begin()), *m1.first, *m1.second,
                (long)(m2.first - v1.begin()), int(ep),
                (long)(mp.first - a.begin()), int(pp));
    return 0;
}
