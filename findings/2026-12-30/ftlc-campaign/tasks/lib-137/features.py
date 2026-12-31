STD = None
FEATURES = [
 dict(slug='01-types-is-corresponding-member', std='c++20', feature='std::is_corresponding_member', paper='P0466R5', page='types/is corresponding member', note='gcc==ftlc cc=0 run=0 identical; clang cc=1 because libstdc++16 type_traits.h gates is_corresponding_member on __has_builtin(__builtin_is_corresponding_member) which clang lacks (clang toolchain limitation, not an ftlc difference; same as lib-016 precedent)', verdict_override='支持', code=r"""#include <type_traits>
#include <cstdio>
struct S { int x; double y; };
struct T { int x; double y; };
struct U { double y; int x; };
int main() {
    std::printf("same_order=%d swapped=%d\n",
        (int)std::is_corresponding_member(&S::x, &T::x),
        (int)std::is_corresponding_member(&S::x, &U::x));
    return 0;
}
"""),
 dict(slug='02-types-is-layout-compatible', std='c++20', feature='std::is_layout_compatible', paper='P0466R5', page='types/is layout compatible', note='', code=r"""#include <type_traits>
#include <cstdio>
struct A { int i; char c; };
struct B { int i; char c; };
struct C { char c; int i; };
int main() {
    std::printf("AB=%d AC=%d intchar=%d\n",
        (int)std::is_layout_compatible_v<A, B>,
        (int)std::is_layout_compatible_v<A, C>,
        (int)std::is_layout_compatible_v<int, char>);
    return 0;
}
"""),
 dict(slug='03-types-is-pointer-interconvertible-base-of', std='c++20', feature='std::is_pointer_interconvertible_base_of', paper='P0466R5', page='types/is pointer interconvertible base of', note='', code=r"""#include <type_traits>
#include <cstdio>
struct B { int b; };
struct D : B { int d; };            // standard-layout derived
struct F { int f; };
struct E : B, F { int e; };         // non-standard-layout
int main() {
    std::printf("BD=%d BE=%d intInt=%d\n",
        (int)std::is_pointer_interconvertible_base_of_v<B, D>,
        (int)std::is_pointer_interconvertible_base_of_v<B, E>,
        (int)std::is_pointer_interconvertible_base_of_v<int, int>);
    return 0;
}
"""),
 dict(slug='04-types-is-pointer-interconvertible-with-class', std='c++20', feature='std::is_pointer_interconvertible_with_class', paper='P0466R5', page='types/is pointer interconvertible with class', note='gcc==ftlc cc=0 run=0 identical; clang cc=1 because libstdc++16 type_traits.h gates is_pointer_interconvertible_with_class on __has_builtin(...) which clang lacks (clang toolchain limitation, not an ftlc difference)', verdict_override='支持', code=r"""#include <type_traits>
#include <cstdio>
struct S { int a; int b; };
struct P : S { int c; };
int main() {
    std::printf("S::a=%d S::b=%d P::c=%d\n",
        (int)std::is_pointer_interconvertible_with_class(&S::a),
        (int)std::is_pointer_interconvertible_with_class(&S::b),
        (int)std::is_pointer_interconvertible_with_class(&P::c));
    return 0;
}
"""),
 dict(slug='05-types-is-same', std='c++20', feature='std::is_same / is_same_v', paper='P0006R0', page='types/is same', note='', code=r"""#include <type_traits>
#include <cstdio>
int main() {
    std::printf("ii=%d ic=%d const=%d\n",
        (int)std::is_same_v<int, int>,
        (int)std::is_same_v<int, const int>,
        (int)std::is_same_v<int&, const int&>);
    return 0;
}
"""),
 dict(slug='06-types-is-unbounded-array', std='c++20', feature='std::is_unbounded_array', paper='P0479R5', page='types/is unbounded array', note='', code=r"""#include <type_traits>
#include <cstdio>
int main() {
    std::printf("u=%d b=%d s=%d\n",
        (int)std::is_unbounded_array_v<int[]>,
        (int)std::is_unbounded_array_v<int[3]>,
        (int)std::is_unbounded_array_v<int>);
    return 0;
}
"""),
 dict(slug='07-types-is-unsigned', std='c++20', feature='std::is_unsigned', paper='LWG 2197', page='types/is unsigned', note='', code=r"""#include <type_traits>
#include <cstdio>
enum class E : unsigned char { A };
int main() {
    std::printf("u=%d i=%d b=%d e=%d\n",
        (int)std::is_unsigned_v<unsigned int>,
        (int)std::is_unsigned_v<int>,
        (int)std::is_unsigned_v<bool>,
        (int)std::is_unsigned_v<E>);
    return 0;
}
"""),
 dict(slug='08-types-remove-cvref', std='c++20', feature='std::remove_cvref', paper='P0550R2', page='types/remove cvref', note='', code=r"""#include <type_traits>
#include <cstdio>
int main() {
    std::printf("cr=%d v=%d r=%d arr=%d\n",
        (int)std::is_same_v<std::remove_cvref_t<const int&>, int>,
        (int)std::is_same_v<std::remove_cvref_t<volatile int>, int>,
        (int)std::is_same_v<std::remove_cvref_t<int&&>, int>,
        (int)std::is_same_v<std::remove_cvref_t<const int[3]>, int[3]>);
    return 0;
}
"""),
 dict(slug='09-types-type-identity', std='c++20', feature='std::type_identity', paper='P0887R1', page='types/type identity', note='', code=r"""#include <type_traits>
#include <cstdio>
template <class T> T pick(std::type_identity_t<T> x) { return x; }
int main() {
    int v = pick<int>(3.9);   // non-deduced context: 3.9 converts to int
    std::printf("v=%d same=%d\n", v, (int)std::is_same_v<std::type_identity_t<int>, int>);
    return 0;
}
"""),
 dict(slug='10-types-type-index-operator-cmp', std='c++20', feature='std::type_index comparisons', paper='C++11', page='types/type index/operator cmp', note='', code=r"""#include <typeindex>
#include <typeinfo>
#include <cstdio>
int main() {
    std::type_index a(typeid(int)), b(typeid(int)), c(typeid(double));
    std::printf("eq=%d ne=%d lt=%d self_lt=%d\n",
        (int)(a == b), (int)(a != c), (int)(a < c), (int)(a < b));
    std::printf("gt=%d le=%d\n", (int)(c > a), (int)(a <= b));
    return 0;
}
"""),
 dict(slug='11-types-type-index-operator-cmp-2', std='c++20', feature='std::type_index relational operators (second page)', paper='C++11', page='types/type index/operator cmp', note='', code=r"""#include <typeindex>
#include <typeinfo>
#include <cstdio>
int main() {
    std::type_index a(typeid(int)), b(typeid(char));
    std::printf("ne=%d lt=%d gt=%d le_self=%d ge_self=%d\n",
        (int)(a != b), (int)(a < b), (int)(a > b), (int)(a <= a), (int)(a >= a));
    return 0;
}
"""),
 dict(slug='12-types-type-index-type-index', std='c++20', feature='std::type_index::type_index', paper='C++11', page='types/type index/type index', note='', code=r"""#include <typeindex>
#include <typeinfo>
#include <cstdio>
int main() {
    std::type_index t1(typeid(int));
    std::type_index t2 = t1;                 // copy
    std::type_index t3(typeid(const int&));   // reference decays in typeid
    std::printf("copy_eq=%d ref_same=%d name_ok=%d\n",
        (int)(t1 == t2), (int)(t1 == t3),
        (int)(t1.name() == typeid(int).name()));
    return 0;
}
"""),
 dict(slug='13-types-underlying-type', std='c++20', feature='std::underlying_type', paper='P0437R1', page='types/underlying type', note='', code=r"""#include <type_traits>
#include <cstdio>
enum class E : short { A = 1 };
enum F : unsigned char { B = 2 };
int main() {
    std::printf("E_short=%d F_uchar=%d size=%d\n",
        (int)std::is_same_v<std::underlying_type_t<E>, short>,
        (int)std::is_same_v<std::underlying_type_t<F>, unsigned char>,
        (int)sizeof(std::underlying_type_t<E>));
    return 0;
}
"""),
 dict(slug='14-utility-feature-test', std='c++20', feature='feature-test macro (__cpp_lib_*)', paper='SD-6', page='utility/feature test', note='', code=r"""#include <version>
#include <cstdio>
int main() {
#ifdef __cpp_lib_concepts
    std::printf("concepts=defined\n");
#else
    std::printf("concepts=missing\n");
#endif
#ifdef __cpp_lib_ranges
    std::printf("ranges=defined\n");
#else
    std::printf("ranges=missing\n");
#endif
    std::printf("cplusplus_ge_20=%d\n", (int)(__cplusplus >= 202002L));
    return 0;
}
"""),
 dict(slug='15-utility-format', std='c++20', feature='std::format', paper='P0645R10', page='utility/format', note='', code=r"""#include <format>
#include <string>
#include <cstdio>
int main() {
    std::string s = std::format("{}-{:02d}", "x", 7);
    std::printf("%s len=%d\n", s.c_str(), (int)s.size());
    return 0;
}
"""),
 dict(slug='16-utility-functional-identity', std='c++20', feature='std::identity', paper='P0896R4', page='utility/functional/identity', note='', code=r"""#include <functional>
#include <cstdio>
int main() {
    std::identity id;
    int x = 42;
    int& r = id(x);
    r = 43;
    std::printf("x=%d same_obj=%d\n", x, (int)(&r == &x));
    return 0;
}
"""),
 dict(slug='17-utility-functional-ranges-equal-to', std='c++20', feature='std::ranges::equal_to', paper='P0896R4', page='utility/functional/ranges/equal to', note='', code=r"""#include <functional>
#include <cstdio>
int main() {
    std::ranges::equal_to eq;
    int a = 1, b = 1;
    int* p = &a; int* q = &b;
    std::printf("eq=%d ne=%d ptrs=%d\n",
        (int)eq(a, b), (int)eq(a, 2), (int)eq(p, q));
    return 0;
}
"""),
 dict(slug='18-utility-functional-ranges-greater', std='c++20', feature='std::ranges::greater', paper='P0896R4', page='utility/functional/ranges/greater', note='', code=r"""#include <functional>
#include <cstdio>
int main() {
    std::ranges::greater gt;
    std::printf("3>2=%d 2>3=%d 2>2=%d\n", (int)gt(3, 2), (int)gt(2, 3), (int)gt(2, 2));
    return 0;
}
"""),
 dict(slug='19-utility-functional-ranges-greater-equal', std='c++20', feature='std::ranges::greater_equal', paper='P0896R4', page='utility/functional/ranges/greater equal', note='', code=r"""#include <functional>
#include <cstdio>
int main() {
    std::ranges::greater_equal ge;
    std::printf("3>=3=%d 2>=3=%d 4>=3=%d\n", (int)ge(3, 3), (int)ge(2, 3), (int)ge(4, 3));
    return 0;
}
"""),
 dict(slug='20-utility-functional-ranges-less', std='c++20', feature='std::ranges::less', paper='P0896R4', page='utility/functional/ranges/less', note='', code=r"""#include <functional>
#include <cstdio>
int main() {
    std::ranges::less lt;
    std::printf("1<2=%d 2<2=%d\n", (int)lt(1, 2), (int)lt(2, 2));
    return 0;
}
"""),
]
