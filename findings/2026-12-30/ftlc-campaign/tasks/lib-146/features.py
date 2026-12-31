STD = None
FEATURES = [
 dict(slug='01-utility-functional-logical-or-void', std='c++14', feature='std::logical_or<void>', paper='N3421', page='utility/functional/logical or void', note='', code=r"""#include <functional>
#include <cstdio>
int main() {
    std::logical_or<void> o;
    std::printf("a=%d b=%d c=%d\n", (int)o(true, false), (int)o(0, 0), (int)o(0, 3));
    return 0;
}
"""),
 dict(slug='02-utility-functional-logical-or-void-2', std='c++14', feature='std::logical_or<void> transparent', paper='N3421', page='utility/functional/logical or void', note='', code=r"""#include <functional>
#include <cstdio>
int main() {
    bool a = true, b = false;
    std::printf("r=%d\n", (int)std::logical_or<void>()(a, b));
    return 0;
}
"""),
 dict(slug='03-utility-ranges-swap', std='c++14', feature='std::ranges::swap (C++20 in C++14 probe)', paper='P0896R4', page='utility/ranges/swap', note='', code=r"""#include <utility>
#include <cstdio>
int main() {
    int x = 1, y = 2;
    std::ranges::swap(x, y);
    std::printf("%d %d\n", x, y);
    return 0;
}
"""),
 dict(slug='04-algorithm', std='c++11', feature='algorithm: sorting family (sort, stable_sort, partial_sort)', paper='N3337', page='algorithm', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{3, 1, 4, 1, 5};
    std::sort(v.begin(), v.end());
    std::printf("s=%d%d%d%d%d\n", v[0], v[1], v[2], v[3], v[4]);
    std::vector<int> u{9, 2, 7};
    std::partial_sort(u.begin(), u.begin() + 1, u.end());
    std::printf("min=%d\n", u[0]);
    return 0;
}
"""),
 dict(slug='05-algorithm-2', std='c++11', feature='algorithm: non-modifying sequence ops', paper='N3337', page='algorithm', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3, 2};
    std::printf("c2=%d cnt=%d adj=%d\n", (int)std::count(v.begin(), v.end(), 2),
        (int)std::distance(v.begin(), std::find(v.begin(), v.end(), 3)),
        (int)std::adjacent_find(v.begin(), v.end()).operator->());
    return 0;
}
"""),
 dict(slug='06-algorithm-3', std='c++11', feature='algorithm: modifying sequence ops (transform, fill, replace)', paper='N3337', page='algorithm', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3};
    std::transform(v.begin(), v.end(), v.begin(), [](int x){ return x * 10; });
    std::fill(v.begin() + 1, v.end(), 0);
    std::printf("%d %d %d\n", v[0], v[1], v[2]);
    return 0;
}
"""),
 dict(slug='07-algorithm-all-any-none-of', std='c++11', feature='std::all_of / any_of / none_of', paper='N3337', page='algorithm/all any none of', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{2, 4, 6};
    std::printf("all=%d any=%d none=%d\n",
        (int)std::all_of(v.begin(), v.end(), [](int x){ return x % 2 == 0; }),
        (int)std::any_of(v.begin(), v.end(), [](int x){ return x > 5; }),
        (int)std::none_of(v.begin(), v.end(), [](int x){ return x < 0; }));
    return 0;
}
"""),
 dict(slug='08-algorithm-copy', std='c++11', feature='std::copy', paper='N3337', page='algorithm/copy', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> a{1, 2, 3}, b(3);
    std::copy(a.begin(), a.end(), b.begin());
    std::printf("%d%d%d ret_ok=%d\n", b[0], b[1], b[2], (int)(std::copy(a.begin(), a.end(), b.begin()) == b.end()));
    return 0;
}
"""),
 dict(slug='09-algorithm-copy-backward', std='c++11', feature='std::copy_backward', paper='N3337', page='algorithm/copy backward', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3, 0, 0};
    std::copy_backward(v.begin(), v.begin() + 2, v.end());
    std::printf("%d%d%d%d%d\n", v[0], v[1], v[2], v[3], v[4]);
    return 0;
}
"""),
 dict(slug='10-algorithm-copy-n', std='c++11', feature='std::copy_n', paper='N3337', page='algorithm/copy n', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> a{5, 6, 7}, b(2, 0);
    std::copy_n(a.begin(), 2, b.begin());
    std::printf("%d %d\n", b[0], b[1]);
    return 0;
}
"""),
 dict(slug='11-algorithm-equal', std='c++11', feature='std::equal', paper='N3337', page='algorithm/equal', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> a{1, 2}, b{1, 2}, c{1, 3};
    std::printf("eq=%d ne=%d range=%d\n", (int)std::equal(a.begin(), a.end(), b.begin()),
        (int)std::equal(a.begin(), a.end(), c.begin()),
        (int)std::equal(a.begin(), a.end(), b.begin(), b.end()));
    return 0;
}
"""),
 dict(slug='12-algorithm-find', std='c++11', feature='std::find / find_if / find_if_not', paper='N3337', page='algorithm/find', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 3, 5, 8};
    auto i1 = std::find(v.begin(), v.end(), 5);
    auto i2 = std::find_if(v.begin(), v.end(), [](int x){ return x > 4; });
    auto i3 = std::find_if_not(v.begin(), v.end(), [](int x){ return x % 2 == 1; });
    std::printf("%d %d %d\n", (int)(i1 - v.begin()), (int)(i2 - v.begin()), (int)(i3 - v.begin()));
    return 0;
}
"""),
 dict(slug='13-algorithm-iota', std='c++11', feature='std::iota', paper='N3337', page='algorithm/iota', note='', code=r"""#include <numeric>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v(4);
    std::iota(v.begin(), v.end(), 10);
    std::printf("%d %d %d %d\n", v[0], v[1], v[2], v[3]);
    return 0;
}
"""),
 dict(slug='14-algorithm-is-heap', std='c++11', feature='std::is_heap', paper='N3337', page='algorithm/is heap', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> h{3, 1, 2}, nh{1, 3, 2};
    std::printf("h=%d nh=%d\n", (int)std::is_heap(h.begin(), h.end()), (int)std::is_heap(nh.begin(), nh.end()));
    return 0;
}
"""),
 dict(slug='15-algorithm-is-heap-until', std='c++11', feature='std::is_heap_until', paper='N3337', page='algorithm/is heap until', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{9, 5, 7, 8, 1};
    auto it = std::is_heap_until(v.begin(), v.end());
    std::printf("until=%d\n", (int)(it - v.begin()));
    return 0;
}
"""),
 dict(slug='16-algorithm-is-partitioned', std='c++11', feature='std::is_partitioned', paper='N3337', page='algorithm/is partitioned', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> a{1, 3, 2, 4}, b{2, 4, 1, 3};
    auto odd = [](int x){ return x % 2 == 1; };
    std::printf("a=%d b=%d\n", (int)std::is_partitioned(a.begin(), a.end(), odd), (int)std::is_partitioned(b.begin(), b.end(), odd));
    return 0;
}
"""),
 dict(slug='17-algorithm-is-permutation', std='c++11', feature='std::is_permutation', paper='N3337', page='algorithm/is permutation', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> a{1, 2, 3}, b{3, 1, 2}, c{1, 2, 2};
    std::printf("p=%d np=%d\n", (int)std::is_permutation(a.begin(), a.end(), b.begin()), (int)std::is_permutation(a.begin(), a.end(), c.begin()));
    return 0;
}
"""),
 dict(slug='18-algorithm-is-sorted', std='c++11', feature='std::is_sorted', paper='N3337', page='algorithm/is sorted', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> a{1, 2, 2}, b{2, 1};
    std::printf("a=%d b=%d gt=%d\n", (int)std::is_sorted(a.begin(), a.end()), (int)std::is_sorted(b.begin(), b.end()),
        (int)std::is_sorted(b.begin(), b.end(), std::greater<int>()));
    return 0;
}
"""),
 dict(slug='19-algorithm-is-sorted-until', std='c++11', feature='std::is_sorted_until', paper='N3337', page='algorithm/is sorted until', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 3, 2, 4};
    auto it = std::is_sorted_until(v.begin(), v.end());
    std::printf("until=%d\n", (int)(it - v.begin()));
    return 0;
}
"""),
 dict(slug='20-algorithm-min', std='c++11', feature='std::min / std::max / std::minmax', paper='N3337', page='algorithm/min', note='', code=r"""#include <algorithm>
#include <cstdio>
int main() {
    std::printf("min=%d max=%d\n", std::min(3, 5), std::max(3, 5));
    std::printf("init=%d\n", std::min({4, 2, 8}));
    return 0;
}
"""),
]
