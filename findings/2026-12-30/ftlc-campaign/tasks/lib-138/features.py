STD = None
FEATURES = [
 dict(slug='01-utility-functional-ranges-less-equal', std='c++20', feature='std::ranges::less_equal', paper='P0896R4', page='utility/functional/ranges/less equal', note='', code=r"""#include <functional>
#include <cstdio>
int main() {
    std::ranges::less_equal le;
    std::printf("1<=1=%d 2<=1=%d 1<=2=%d\n", (int)le(1, 1), (int)le(2, 1), (int)le(1, 2));
    return 0;
}
"""),
 dict(slug='02-utility-functional-ranges-not-equal-to', std='c++20', feature='std::ranges::not_equal_to', paper='P0896R4', page='utility/functional/ranges/not equal to', note='', code=r"""#include <functional>
#include <cstdio>
int main() {
    std::ranges::not_equal_to ne;
    std::printf("1!=2=%d 1!=1=%d\n", (int)ne(1, 2), (int)ne(1, 1));
    return 0;
}
"""),
 dict(slug='03-utility-functional-ref', std='c++20', feature='std::ref / std::cref', paper='C++11', page='utility/functional/ref', note='', code=r"""#include <functional>
#include <cstdio>
int main() {
    int x = 1;
    auto r = std::ref(x);
    r.get() = 5;
    std::cref(x).get();               // read-only view
    std::printf("x=%d\n", x);
    return 0;
}
"""),
 dict(slug='04-utility-functional-unwrap-reference', std='c++20', feature='std::unwrap_reference', paper='P0318R1', page='utility/functional/unwrap reference', note='', code=r"""#include <functional>
#include <type_traits>
#include <cstdio>
int main() {
    std::printf("rw=%d plain=%d rr=%d\n",
        (int)std::is_same_v<std::unwrap_reference_t<std::reference_wrapper<int>>, int&>,
        (int)std::is_same_v<std::unwrap_reference_t<int>, int>,
        (int)std::is_same_v<std::unwrap_ref_decay_t<std::reference_wrapper<int>>, int>);
    return 0;
}
"""),
 dict(slug='05-utility-in-range', std='c++20', feature='std::in_range', paper='P0586R2', page='utility/in range', note='', code=r"""#include <utility>
#include <cstdio>
int main() {
    std::printf("a=%d b=%d c=%d d=%d\n",
        (int)std::in_range<int>(5u),
        (int)std::in_range<unsigned>(-1),
        (int)std::in_range<unsigned char>(255),
        (int)std::in_range<unsigned char>(256));
    return 0;
}
"""),
 dict(slug='06-utility-initializer-list', std='c++20', feature='std::initializer_list', paper='N2672', page='utility/initializer list', note='', code=r"""#include <initializer_list>
#include <cstdio>
int sum(std::initializer_list<int> l) { int s = 0; for (int v : l) s += v; return s; }
int main() {
    std::initializer_list<int> il = {1, 2, 3, 4};
    std::printf("sum=%d size=%d nonnull=%d\n", sum(il), (int)il.size(), (int)(il.begin() != il.end()));
    std::initializer_list<int> nil{};
    std::printf("empty_size=%d empty_begin=%d\n", (int)nil.size(), (int)(nil.begin() == nil.end()));
    return 0;
}
"""),
 dict(slug='07-utility-optional-operator-cmp', std='c++20', feature='std::optional comparisons', paper='P0307R2', page='utility/optional/operator cmp', note='', code=r"""#include <optional>
#include <cstdio>
int main() {
    std::optional<int> a(1), b(2), n;
    std::printf("a<b=%d b>a=%d n<a=%d n==n=%d a==1=%d\n",
        (int)(a < b), (int)(b > a), (int)(n < a), (int)(n == n), (int)(a == 1));
    return 0;
}
"""),
 dict(slug='08-utility-pair-make-pair', std='c++20', feature='std::make_pair', paper='C++11', page='utility/pair/make pair', note='', code=r"""#include <utility>
#include <type_traits>
#include <cstdio>
int main() {
    auto p = std::make_pair(1, 2.5);
    std::printf("f=%d s=%.1f is_pair=%d\n", p.first, p.second,
        (int)std::is_same_v<decltype(p), std::pair<int, double>>);
    return 0;
}
"""),
 dict(slug='09-utility-pair-operator-cmp', std='c++20', feature='std::pair comparisons', paper='P1614R2', page='utility/pair/operator cmp', note='', code=r"""#include <utility>
#include <cstdio>
int main() {
    std::pair<int, int> a{1, 2}, b{1, 3}, c{1, 2};
    std::printf("lt=%d eq=%d ge=%d le=%d\n",
        (int)(a < b), (int)(a == c), (int)(b >= a), (int)(a <= c));
    return 0;
}
"""),
 dict(slug='10-utility-ranges-swap', std='c++20', feature='std::ranges::swap', paper='P0896R4', page='utility/ranges/swap', note='', code=r"""#include <concepts>
#include <utility>
#include <cstdio>
int main() {
    int x = 1, y = 2;
    std::ranges::swap(x, y);
    int arr[2] = {3, 4}, brr[2] = {5, 6};
    std::ranges::swap(arr, brr);
    std::printf("x=%d y=%d a0=%d b0=%d\n", x, y, arr[0], brr[0]);
    return 0;
}
"""),
 dict(slug='11-utility-tuple-operator-cmp', std='c++20', feature='std::tuple comparisons', paper='P1614R2', page='utility/tuple/operator cmp', note='', code=r"""#include <tuple>
#include <cstdio>
int main() {
    std::tuple<int, int> a{1, 2}, b{1, 3};
    std::printf("lt=%d eq=%d ge=%d\n", (int)(a < b), (int)(a == a), (int)(b >= a));
    return 0;
}
"""),
 dict(slug='12-utility-tuple-tuple-cat', std='c++20', feature='std::tuple_cat', paper='C++11', page='utility/tuple/tuple cat', note='', code=r"""#include <tuple>
#include <cstdio>
int main() {
    auto t = std::tuple_cat(std::make_tuple(1), std::make_tuple(2.5, 'c'), std::tuple<>());
    std::printf("size=%d a=%d b=%.1f c=%c\n", (int)std::tuple_size<decltype(t)>::value,
        std::get<0>(t), std::get<1>(t), std::get<2>(t));
    return 0;
}
"""),
 dict(slug='13-utility-variadic', std='c++20', feature='variadic templates (sizeof...)', paper='N2242', page='utility/variadic', note='', code=r"""#include <cstdio>
template <class... T> int count(T...) { return (int)sizeof...(T); }
template <class... T> int sum(T... v) { return (... + v); }
int main() {
    std::printf("n0=%d n3=%d sum=%d\n", count(), count(1, 2, 3), sum(1, 2, 3, 4));
    return 0;
}
"""),
 dict(slug='14-algorithm', std='c++17', feature='std::sort / stable_sort / nth_element (algorithm overview)', paper='N3337', page='algorithm', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{5, 2, 8, 1, 9};
    std::sort(v.begin(), v.end());
    std::printf("s=%d%d%d%d%d\n", v[0], v[1], v[2], v[3], v[4]);
    std::nth_element(v.begin(), v.begin() + 2, v.end());
    std::printf("nth=%d\n", v[2]);
    return 0;
}
"""),
 dict(slug='15-algorithm-2', std='c++17', feature='binary_search / lower_bound / upper_bound', paper='N3337', page='algorithm', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 3, 3, 5, 7};
    std::printf("bs=%d lb=%d ub=%d\n",
        (int)std::binary_search(v.begin(), v.end(), 3),
        (int)(std::lower_bound(v.begin(), v.end(), 3) - v.begin()),
        (int)(std::upper_bound(v.begin(), v.end(), 3) - v.begin()));
    return 0;
}
"""),
 dict(slug='16-algorithm-accumulate', std='c++17', feature='std::accumulate', paper='N3337', page='algorithm/accumulate', note='', code=r"""#include <numeric>
#include <vector>
#include <functional>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3, 4};
    int s = std::accumulate(v.begin(), v.end(), 0);
    int p = std::accumulate(v.begin(), v.end(), 1, std::multiplies<int>());
    std::printf("s=%d p=%d\n", s, p);
    return 0;
}
"""),
 dict(slug='17-algorithm-for-each', std='c++17', feature='std::for_each', paper='N3337', page='algorithm/for each', note='', code=r"""#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3};
    std::for_each(v.begin(), v.end(), [](int& x){ x *= 2; });
    struct Acc { int n = 0; void operator()(int) { ++n; } };
    Acc acc = std::for_each(v.begin(), v.end(), Acc{});
    std::printf("%d%d%d n=%d\n", v[0], v[1], v[2], acc.n);
    return 0;
}
"""),
 dict(slug='18-algorithm-minmax', std='c++17', feature='std::minmax', paper='N3337', page='algorithm/minmax', note='', code=r"""#include <algorithm>
#include <utility>
#include <cstdio>
int main() {
    auto p = std::minmax(3, 7);
    auto q = std::minmax({5, 1, 9, 2});
    std::printf("a=%d b=%d c=%d d=%d\n", p.first, p.second, q.first, q.second);
    return 0;
}
"""),
 dict(slug='19-algorithm-partial-sum', std='c++17', feature='std::partial_sum', paper='N3337', page='algorithm/partial sum', note='', code=r"""#include <numeric>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3, 4}, o(v.size());
    std::partial_sum(v.begin(), v.end(), o.begin());
    std::printf("%d %d %d %d\n", o[0], o[1], o[2], o[3]);
    return 0;
}
"""),
 dict(slug='20-atomic-atomic-is-always-lock-free', std='c++17', feature='std::atomic<T>::is_always_lock_free', paper='P0152R1', page='atomic/atomic/is always lock free', note='', code=r"""#include <atomic>
#include <cstdio>
int main() {
    std::printf("int=%d char=%d\n",
        (int)std::atomic<int>::is_always_lock_free,
        (int)std::atomic<char>::is_always_lock_free);
    std::atomic<int> x{1};
    std::printf("runtime=%d val=%d\n", (int)x.is_lock_free(), x.load());
    return 0;
}
"""),
]
