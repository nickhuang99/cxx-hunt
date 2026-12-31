STD = None
FEATURES = [
 dict(slug='01-types-disjunction', std='c++17', feature='std::disjunction', paper='P0013R1', page='types/disjunction', note='', code=r"""#include <type_traits>
#include <cstdio>
int main() {
    std::printf("ft=%d tf=%d ff=%d\n",
        (int)std::disjunction<std::false_type, std::true_type>::value,
        (int)std::disjunction<std::true_type, std::false_type>::value,
        (int)std::disjunction<std::false_type, std::false_type>::value);
    return 0;
}
"""),
 dict(slug='02-types-enable-if', std='c++17', feature='std::enable_if', paper='C++11', page='types/enable if', note='', code=r"""#include <type_traits>
#include <cstdio>
template <class T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
int f(T x) { return (int)x + 1; }
int main() {
    std::printf("f=%d sfinae=%d\n", f(41), (int)std::is_same<std::enable_if<true, int>::type, int>::value);
    return 0;
}
"""),
 dict(slug='03-types-extent', std='c++17', feature='std::extent', paper='C++11', page='types/extent', note='', code=r"""#include <type_traits>
#include <cstdio>
int main() {
    std::printf("a=%d b=%d c=%d\n", (int)std::extent<int[3]>::value, (int)std::extent<int[]>::value, (int)std::extent<int[2][4], 1>::value);
    return 0;
}
"""),
 dict(slug='04-types-has-unique-object-representations', std='c++17', feature='std::has_unique_object_representations', paper='P0003R5', page='types/has unique object representations', note='', code=r"""#include <type_traits>
#include <cstdio>
struct A { int x; };
struct B { float f; };
int main() {
    std::printf("u=%d i=%d f=%d p=%d\n",
        (int)std::has_unique_object_representations_v<unsigned>,
        (int)std::has_unique_object_representations_v<int>,
        (int)std::has_unique_object_representations_v<float>,
        (int)std::has_unique_object_representations_v<int*>);
    (void)sizeof(A); (void)sizeof(B);
    return 0;
}
"""),
 dict(slug='05-types-has-virtual-destructor', std='c++17', feature='std::has_virtual_destructor', paper='C++11', page='types/has virtual destructor', note='', code=r"""#include <type_traits>
#include <cstdio>
struct A { virtual ~A() {} };
struct B { ~B() {} };
int main() {
    std::printf("a=%d b=%d i=%d\n",
        (int)std::has_virtual_destructor<A>::value,
        (int)std::has_virtual_destructor<B>::value,
        (int)std::has_virtual_destructor<int>::value);
    return 0;
}
"""),
 dict(slug='06-types-integral-constant', std='c++17', feature='std::integral_constant / bool_constant', paper='N4389', page='types/integral constant', note='', code=r"""#include <type_traits>
#include <cstdio>
int main() {
    using C = std::integral_constant<int, 5>;
    using T = std::bool_constant<true>;
    std::printf("v=%d t=%d conv=%d\n", C::value, (int)T::value, (int)C{});
    return 0;
}
"""),
 dict(slug='07-types-integral-constant-2', std='c++17', feature='std::true_type / std::false_type', paper='C++11', page='types/integral constant', note='', code=r"""#include <type_traits>
#include <cstdio>
int main() {
    std::printf("t=%d f=%d same=%d\n",
        (int)std::true_type::value, (int)std::false_type::value,
        (int)std::is_same<std::true_type, std::integral_constant<bool, true>>::value);
    return 0;
}
"""),
 dict(slug='08-types-is-abstract', std='c++17', feature='std::is_abstract', paper='C++11', page='types/is abstract', note='', code=r"""#include <type_traits>
#include <cstdio>
struct A { virtual void f() = 0; };
struct B { void f() {} };
int main() {
    std::printf("a=%d b=%d i=%d\n", (int)std::is_abstract<A>::value, (int)std::is_abstract<B>::value, (int)std::is_abstract<int>::value);
    return 0;
}
"""),
 dict(slug='09-types-is-aggregate', std='c++17', feature='std::is_aggregate', paper='N4510 / P0006R0', page='types/is aggregate', note='', code=r"""#include <type_traits>
#include <cstdio>
struct Agg { int a; int b; };
struct NoAgg { NoAgg() {} int a; };
int main() {
    std::printf("agg=%d no=%d i=%d\n", (int)std::is_aggregate<Agg>::value, (int)std::is_aggregate<NoAgg>::value, (int)std::is_aggregate<int>::value);
    return 0;
}
"""),
 dict(slug='10-types-is-invocable', std='c++17', feature='std::is_invocable', paper='N4487 / P0077R2', page='types/is invocable', note='', code=r"""#include <type_traits>
#include <cstdio>
int f(int);
struct F { int operator()(double) const; };
int main() {
    std::printf("f=%d F=%d bad=%d ret=%d\n",
        (int)std::is_invocable<decltype(f), int>::value,
        (int)std::is_invocable<F, int>::value,
        (int)std::is_invocable<decltype(f), const char*>::value,
        (int)std::is_invocable_r<int, decltype(f), int>::value);
    return 0;
}
"""),
 dict(slug='11-types-is-scoped-enum', std='c++17', feature='std::is_scoped_enum', paper='P1038R1', page='types/is scoped enum', note='ftlc accepts C++23 std::is_scoped_enum under -std=c++17 (gcc/clang reject) — newer-standard library leak family (known #1365/#1371/#1373/#1494; same entity as wave-1 lib-098/05)', code=r"""#include <type_traits>
#include <cstdio>
enum class E { A };
enum U { B };
int main() {
    std::printf("e=%d u=%d i=%d\n", (int)std::is_scoped_enum<E>::value, (int)std::is_scoped_enum<U>::value, (int)std::is_scoped_enum<int>::value);
    return 0;
}
"""),
 dict(slug='12-types-is-swappable', std='c++17', feature='std::is_swappable', paper='P0185R1', page='types/is swappable', note='', code=r"""#include <type_traits>
#include <utility>
#include <cstdio>
struct NoSwap { NoSwap(NoSwap&&) = delete; };
int main() {
    std::printf("i=%d ns=%d ni=%d\n",
        (int)std::is_swappable<int>::value,
        (int)std::is_swappable<int&>::value,
        (int)std::is_swappable<NoSwap>::value);
    return 0;
}
"""),
 dict(slug='13-types-negation', std='c++17', feature='std::negation', paper='P0013R1', page='types/negation', note='', code=r"""#include <type_traits>
#include <cstdio>
int main() {
    std::printf("a=%d b=%d\n", (int)std::negation<std::true_type>::value, (int)std::negation<std::false_type>::value);
    return 0;
}
"""),
 dict(slug='14-types-numeric-limits-max-digits10', std='c++17', feature='std::numeric_limits<T>::max_digits10', paper='N3337', page='types/numeric limits/max digits10', note='', code=r"""#include <limits>
#include <cstdio>
int main() {
    std::printf("d=%d f=%d i=%d\n",
        (int)std::numeric_limits<double>::max_digits10,
        (int)std::numeric_limits<float>::max_digits10,
        (int)std::numeric_limits<int>::max_digits10);
    return 0;
}
"""),
 dict(slug='15-types-remove-cvref', std='c++17', feature='std::remove_cvref', paper='P0550R2', page='types/remove cvref', note='ftlc accepts C++20 std::remove_cvref_t under -std=c++17 (gcc/clang reject) — newer-standard library leak family (known #1610; same entity as wave-1 lib-098/13)', code=r"""#include <type_traits>
#include <cstdio>
int main() {
    std::printf("cr=%d v=%d r=%d\n",
        (int)std::is_same_v<std::remove_cvref_t<const int&>, int>,
        (int)std::is_same_v<std::remove_cvref_t<volatile int>, int>,
        (int)std::is_same_v<std::remove_cvref_t<int&&>, int>);
    return 0;
}
"""),
 dict(slug='16-types-result-of', std='c++17', feature='std::result_of', paper='N3462', page='types/result of', note='', code=r"""#include <type_traits>
#include <cstdio>
int f(double);
struct F { int operator()(int); };
int main() {
    std::printf("f=%d F=%d\n",
        (int)std::is_same<std::result_of<decltype(f)&(int)>::type, int>::value,
        (int)std::is_same<std::result_of<F&(double)>::type, int>::value);
    return 0;
}
"""),
 dict(slug='17-types-void-t', std='c++17', feature='std::void_t', paper='N3911', page='types/void t', note='', code=r"""#include <type_traits>
#include <cstdio>
template <class T, class = void> struct HasFoo : std::false_type {};
template <class T> struct HasFoo<T, std::void_t<decltype(std::declval<T>().foo())>> : std::true_type {};
struct A { int foo(); };
struct B {};
int main() {
    std::printf("a=%d b=%d\n", (int)HasFoo<A>::value, (int)HasFoo<B>::value);
    return 0;
}
"""),
 dict(slug='18-utility-any-any-cast', std='c++17', feature='std::any_cast', paper='P0220R1', page='utility/any/any cast', note='', code=r"""#include <any>
#include <cstdio>
int main() {
    std::any a = 5;
    int* p = std::any_cast<int>(&a);
    std::printf("v=%d null=%d\n", *p, (int)(std::any_cast<double>(&a) == nullptr));
    try { (void)std::any_cast<double>(std::any(5)); }
    catch (const std::bad_any_cast&) { std::printf("bad_any_cast\n"); }
    return 0;
}
"""),
 dict(slug='19-utility-any-make-any', std='c++17', feature='std::make_any', paper='P0220R1', page='utility/any/make any', note='', code=r"""#include <any>
#include <string>
#include <cstdio>
int main() {
    std::any a = std::make_any<int>(7);
    std::any b = std::make_any<std::string>(3, 'x');
    std::printf("a=%d b=%s\n", std::any_cast<int>(a), std::any_cast<std::string>(b).c_str());
    return 0;
}
"""),
 dict(slug='20-utility-any-swap2', std='c++17', feature='std::swap(std::any)', paper='P0220R1', page='utility/any/swap2', note='', code=r"""#include <any>
#include <string>
#include <cstdio>
int main() {
    std::any a = 1, b = std::string("s");
    std::swap(a, b);
    std::printf("a_is_str=%d b_int=%d\n", (int)(a.type() == typeid(std::string)), std::any_cast<int>(b));
    return 0;
}
"""),
]
