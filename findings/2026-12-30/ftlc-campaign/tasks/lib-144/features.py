STD = None
FEATURES = [
 dict(slug='01-utility-functional-boyer-moore-horspool-searcher', std='c++17', feature='std::boyer_moore_horspool_searcher', paper='P0220R1', page='utility/functional/boyer moore horspool searcher', note='', code=r"""#include <algorithm>
#include <algorithm>
#include <algorithm>
#include <functional>
#include <string>
#include <cstdio>
int main() {
    std::string hay = "alpha beta gamma", pat = "beta";
    std::boyer_moore_horspool_searcher searcher(pat.begin(), pat.end());
    auto it = std::search(hay.begin(), hay.end(), searcher);
    std::printf("pos=%d\n", it == hay.end() ? -1 : (int)(it - hay.begin()));
    return 0;
}
"""),
 dict(slug='02-utility-functional-boyer-moore-searcher', std='c++17', feature='std::boyer_moore_searcher', paper='P0220R1', page='utility/functional/boyer moore searcher', note='', code=r"""#include <functional>
#include <string>
#include <cstdio>
int main() {
    std::string hay = "hello world", pat = "world";
    std::boyer_moore_searcher searcher(pat.begin(), pat.end());
    auto it = std::search(hay.begin(), hay.end(), searcher);
    std::printf("pos=%d\n", it == hay.end() ? -1 : (int)(it - hay.begin()));
    return 0;
}
"""),
 dict(slug='03-utility-functional-default-searcher', std='c++17', feature='std::default_searcher', paper='P0220R1', page='utility/functional/default searcher', note='', code=r"""#include <functional>
#include <string>
#include <cstdio>
int main() {
    std::string hay = "abcabx", pat = "ab";
    auto searcher = std::default_searcher(pat.begin(), pat.end());
    auto it = std::search(hay.begin(), hay.end(), searcher);
    std::printf("pos=%d\n", (int)(it - hay.begin()));
    return 0;
}
"""),
 dict(slug='04-utility-functional-function-deduction-guides', std='c++17', feature='std::function deduction guides', paper='P0433R2', page='utility/functional/function/deduction guides', note='', code=r"""#include <functional>
#include <cstdio>
#include <type_traits>
int g(int x) { return x * 2; }
int main() {
    std::function f(g);            // deduces function<int(int)>
    std::function h = [](double d){ return (int)d; };
    std::printf("f=%d h=%d is_fn=%d\n", f(3), h(2.5),
        (int)std::is_same<decltype(f), std::function<int(int)>>::value);
    return 0;
}
"""),
 dict(slug='05-utility-functional-function-uses-allocator', std='c++17', feature='std::uses_allocator<std::function>', paper='C++11', page='utility/functional/function/uses allocator', note='', code=r"""#include <functional>
#include <memory>
#include <type_traits>
#include <cstdio>
int main() {
    std::printf("alloc=%d allocvoid=%d\n",
        (int)std::uses_allocator<std::function<void()>, std::allocator<int>>::value,
        (int)std::uses_allocator<std::function<void()>, std::allocator<void>>::value);
    return 0;
}
"""),
 dict(slug='06-utility-functional-not-fn', std='c++17', feature='std::not_fn', paper='P0005R4', page='utility/functional/not fn', note='', code=r"""#include <functional>
#include <cstdio>
int main() {
    auto n = std::not_fn([](int x){ return x > 0; });
    std::printf("a=%d b=%d\n", (int)n(1), (int)n(-1));
    return 0;
}
"""),
 dict(slug='07-utility-functional-reference-wrapper-operator-cmp', std='c++17', feature='std::reference_wrapper comparisons', paper='C++11', page='utility/functional/reference wrapper/operator cmp', note='', code=r"""#include <functional>
#include <cstdio>
int main() {
    int x = 1, y = 2;
    std::reference_wrapper<int> rx = x, ry = y;
    std::printf("eq=%d lt=%d\n", (int)(rx == std::ref(x)), (int)(rx < ry));
    return 0;
}
"""),
 dict(slug='08-utility-move-if-noexcept', std='c++17', feature='std::move_if_noexcept', paper='C++11', page='utility/move if noexcept', note='', code=r"""#include <utility>
#include <type_traits>
#include <cstdio>
struct A { A() = default; A(const A&) {} };
int main() {
    int x = 1;
    auto&& r = std::move_if_noexcept(x);
    std::printf("copy=%d val=%d\n", (int)std::is_lvalue_reference<decltype(r)>::value, r);
    return 0;
}
"""),
 dict(slug='09-utility-optional-bad-optional-access', std='c++17', feature='std::bad_optional_access', paper='P0220R1', page='utility/optional/bad optional access', note='', code=r"""#include <optional>
#include <cstring>
#include <cstdio>
int main() {
    std::optional<int> o;
    try { (void)o.value(); }
    catch (const std::bad_optional_access& e) { std::printf("caught=%d\n", (int)(strlen(e.what()) > 0)); }
    std::printf("value_or=%d\n", o.value_or(9));
    return 0;
}
"""),
 dict(slug='10-utility-optional-hash', std='c++17', feature='std::hash<std::optional>', paper='P0220R1', page='utility/optional/hash', note='', code=r"""#include <optional>
#include <functional>
#include <cstdio>
int main() {
    std::hash<std::optional<int>> h;
    std::hash<int> hi;
    std::optional<int> a(5), b(5), n;
    std::printf("eq=%d val=%d ne=%d\n", (int)(h(a) == h(b)), (int)(h(a) == hi(5)), (int)(h(n) != h(a)));
    return 0;
}
"""),
 dict(slug='11-utility-optional-make-optional', std='c++17', feature='std::make_optional', paper='P0220R1', page='utility/optional/make optional', note='', code=r"""#include <optional>
#include <string>
#include <cstdio>
int main() {
    auto a = std::make_optional(5);
    auto b = std::make_optional<std::string>("hi");
    std::printf("a=%d b=%s has=%d\n", *a, b->c_str(), (int)a.has_value());
    return 0;
}
"""),
 dict(slug='12-utility-optional-nullopt', std='c++17', feature='std::nullopt', paper='P0220R1', page='utility/optional/nullopt', note='', code=r"""#include <optional>
#include <cstdio>
int main() {
    std::optional<int> a = std::nullopt;
    std::optional<int> b{std::nullopt};
    std::optional<int> c(5);
    c = std::nullopt;
    std::printf("a=%d b=%d c=%d eq=%d\n", (int)a.has_value(), (int)b.has_value(), (int)c.has_value(), (int)(a == std::nullopt));
    return 0;
}
"""),
 dict(slug='13-utility-optional-nullopt-t', std='c++17', feature='std::nullopt_t', paper='P0220R1', page='utility/optional/nullopt t', note='', code=r"""#include <optional>
#include <type_traits>
#include <cstdio>
int main() {
    std::printf("is=%d\n", (int)std::is_same<decltype(std::nullopt), const std::nullopt_t>::value);
    std::printf("nothrow=%d\n", (int)noexcept(std::nullopt_t(std::nullopt)));
    return 0;
}
"""),
 dict(slug='14-utility-optional-operator-cmp', std='c++17', feature='std::optional comparisons', paper='P0307R2', page='utility/optional/operator cmp', note='', code=r"""#include <optional>
#include <cstdio>
int main() {
    std::optional<int> a(1), b(2), n;
    std::printf("lt=%d eq=%d n_lt=%d val=%d\n", (int)(a < b), (int)(a == a), (int)(n < a), (int)(a == std::optional<int>(1)));
    return 0;
}
"""),
 dict(slug='15-utility-optional-swap2', std='c++17', feature='std::swap(std::optional)', paper='P0220R1', page='utility/optional/swap2', note='', code=r"""#include <optional>
#include <cstdio>
int main() {
    std::optional<int> a(1), b(2), n;
    std::swap(a, b);
    std::swap(a, n);
    std::printf("a=%d b=%d n=%d nval=%d\n", (int)a.has_value(), *b, (int)n.has_value(), *n);
    return 0;
}
"""),
 dict(slug='16-utility-pair-deduction-guides', std='c++17', feature='std::pair deduction guides', paper='P0433R2', page='utility/pair/deduction guides', note='', code=r"""#include <utility>
#include <type_traits>
#include <cstdio>
int main() {
    std::pair p{1, 2.5};     // pair<int,double>
    std::printf("f=%d s=%.1f is=%d\n", p.first, p.second, (int)std::is_same<decltype(p), std::pair<int, double>>::value);
    return 0;
}
"""),
 dict(slug='17-utility-piecewise-construct', std='c++17', feature='std::piecewise_construct', paper='C++11', page='utility/piecewise construct', note='', code=r"""#include <utility>
#include <tuple>
#include <string>
#include <cstdio>
int main() {
    std::pair<int, std::string> p(std::piecewise_construct, std::forward_as_tuple(3), std::forward_as_tuple(2, 'x'));
    std::printf("a=%d b=%s\n", p.first, p.second.c_str());
    return 0;
}
"""),
 dict(slug='18-utility-tuple-element', std='c++17', feature='std::tuple_element', paper='C++11', page='utility/tuple element', note='', code=r"""#include <tuple>
#include <type_traits>
#include <cstdio>
int main() {
    using T = std::tuple<int, double, char>;
    std::printf("0=%d 1=%d 2=%d\n",
        (int)std::is_same<std::tuple_element<0, T>::type, int>::value,
        (int)std::is_same<std::tuple_element<1, T>::type, double>::value,
        (int)std::is_same<std::tuple_element<2, T>::type, char>::value);
    return 0;
}
"""),
 dict(slug='19-utility-tuple-deduction-guides', std='c++17', feature='std::tuple deduction guides', paper='P0433R2', page='utility/tuple/deduction guides', note='', code=r"""#include <tuple>
#include <type_traits>
#include <cstdio>
int main() {
    std::tuple t{1, 2.0, 'c'};
    std::printf("size=%d is=%d\n", (int)std::tuple_size<decltype(t)>::value,
        (int)std::is_same<decltype(t), std::tuple<int, double, char>>::value);
    return 0;
}
"""),
 dict(slug='20-utility-tuple-ignore', std='c++17', feature='std::ignore / std::tie', paper='C++11', page='utility/tuple/ignore', note='', code=r"""#include <tuple>
#include <cstdio>
int main() {
    int a, b;
    std::tie(a, std::ignore, b) = std::make_tuple(1, 2, 3);
    std::printf("a=%d b=%d\n", a, b);
    std::ignore = 42;
    return 0;
}
"""),
]
