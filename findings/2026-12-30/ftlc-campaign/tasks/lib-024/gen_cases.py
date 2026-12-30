STD = "c++20"
# lib-024 — matrix/untested-100-batches.tsv lib-024 行（20 页，C++20）
# 页表（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）:
#  concepts/predicate, concepts/relation, concepts/equivalence_relation,
#  concepts/strict_weak_order, concepts/boolean-testable, types/is_bounded_array,
#  types/is_unbounded_array, types/is_convertible, types/is_layout_compatible,
#  types/is_pointer_interconvertible_base_of, types/is_pointer_interconvertible_with_class,
#  types/is_corresponding_member, types/remove_cvref, types/common_reference, types/type_identity,
#  types/common_reference(2), named_req/EqualityComparable, named_req/LessThanComparable,
#  numeric/random/uniform_random_bit_generator, named_req/ContiguousIterator
CASES = [
 ('01-concepts-predicate', 'std::predicate', 'P0898R3', '[page concepts/predicate] concept std::predicate：bool 返回与可转 bool 两种调用体 + 非可调用',
  r"""#include <concepts>
#include <cstdio>
struct P { bool operator()(int x) const { return x > 0; } };
struct Q { int operator()(int x) const { return x + 1; } };
int main(){
  printf("%d %d %d\n", (int)std::predicate<P, int>, (int)std::predicate<Q, int>,
         (int)std::predicate<void, int>);
}"""),
 ('02-concepts-relation', 'std::relation', 'P0898R3', '[page concepts/relation] concept std::relation：同型二元谓词 + 非 relation 的一元调用体',
  r"""#include <concepts>
#include <cstdio>
struct Lt { bool operator()(int a, int b) const { return a < b; } };
struct Un { bool operator()(int a) const { return a > 0; } };
int main(){
  printf("%d %d\n", (int)std::relation<Lt, int, int>, (int)std::relation<Un, int, int>);
}"""),
 ('03-concepts-equivalence-relation', 'std::equivalence_relation', 'P0898R3', '[page concepts/equivalence_relation] concept std::equivalence_relation：等价关系签名（同型二元，结果 boolean-testable）',
  r"""#include <concepts>
#include <cstdio>
struct Eq { bool operator()(int a, int b) const { return a == b; } };
struct Lt { bool operator()(int a, int b) const { return a < b; } };
int main(){
  printf("%d %d %d\n", (int)std::equivalence_relation<Eq, int, int>,
         (int)std::equivalence_relation<Lt, int, int>,
         (int)std::equivalence_relation<int, int, int>);
}"""),
 ('04-concepts-strict-weak-order', 'std::strict_weak_order', 'P0898R3', '[page concepts/strict_weak_order] concept std::strict_weak_order：严格弱序签名',
  r"""#include <concepts>
#include <cstdio>
struct Lt { bool operator()(int a, int b) const { return a < b; } };
struct Un { bool operator()(int a) const { return a < 0; } };
int main(){
  printf("%d %d\n", (int)std::strict_weak_order<Lt, int, int>, (int)std::strict_weak_order<Un, int, int>);
}"""),
 ('05-concepts-boolean-testable', 'std::boolean-testable', 'P0898R3', '[page concepts/boolean-testable] exposition-only concept boolean-testable（不可命名）→ 经 std::predicate 观测：返回隐式可转 bool 的 Good 满足、explicit operator bool 不满足、operator! 返回非 bool 不满足',
  r"""#include <concepts>
#include <cstdio>
struct Good { operator bool() const { return true; } };
struct ExplicitB { explicit operator bool() const { return true; } };
struct NB {};
struct BadNot { operator bool() const { return true; } NB operator!() const { return {}; } };
struct FGood { Good operator()(int) const { return {}; } };
struct FExplicit { ExplicitB operator()(int) const { return {}; } };
struct FBadNot { BadNot operator()(int) const { return {}; } };
int main(){
  printf("%d %d %d\n", (int)std::predicate<FGood, int>, (int)std::predicate<FExplicit, int>,
         (int)std::predicate<FBadNot, int>);
}"""),
 ('06-types-is-bounded-array', 'std::is_bounded_array', 'P0339R6', '[page types/is_bounded_array] type trait is_bounded_array：int[3] / int[2][3] / int / int[]',
  r"""#include <type_traits>
#include <cstdio>
int main(){
  printf("%d %d %d %d\n", (int)std::is_bounded_array<int[3]>::value,
         (int)std::is_bounded_array_v<int[2][3]>, (int)std::is_bounded_array_v<int>,
         (int)std::is_bounded_array_v<int[]>);
}"""),
 ('07-types-is-unbounded-array', 'std::is_unbounded_array', 'P0339R6', '[page types/is_unbounded_array] type trait is_unbounded_array：int[] / int[3] / int',
  r"""#include <type_traits>
#include <cstdio>
int main(){
  printf("%d %d %d\n", (int)std::is_unbounded_array<int[]>::value,
         (int)std::is_unbounded_array_v<int[3]>, (int)std::is_unbounded_array_v<int>);
}"""),
 ('08-types-is-convertible', 'std::is_convertible', 'N2255', '[page types/is_convertible] type trait is_convertible：int->long / Derived*->Base* / Base*->Derived* / void->int',
  r"""#include <type_traits>
#include <cstdio>
struct Base {}; struct Derived : Base {};
int main(){
  printf("%d %d %d %d\n", (int)std::is_convertible_v<int, long>,
         (int)std::is_convertible_v<Derived*, Base*>, (int)std::is_convertible_v<Base*, Derived*>,
         (int)std::is_convertible_v<void, int>);
}"""),
 ('09-types-is-layout-compatible', 'std::is_layout_compatible', 'P0466R5', '[page types/is_layout_compatible] type trait is_layout_compatible：同序结构体为真、异序为假',
  r"""#include <type_traits>
#include <cstdio>
struct A { int a; char c; };
struct B { int a; char c; };
struct C { char c; int a; };
int main(){
  printf("%d %d %d\n", (int)std::is_layout_compatible_v<A, B>,
         (int)std::is_layout_compatible_v<A, C>, (int)std::is_layout_compatible_v<A, A>);
}"""),
 ('10-types-is-pointer-interconvertible-base-of', 'std::is_pointer_interconvertible_base_of', 'P0466R5', '[page types/is_pointer_interconvertible_base_of] type trait is_pointer_interconvertible_base_of：Derived : Base 与无关类',
  r"""#include <type_traits>
#include <cstdio>
struct Base { int b; };
struct Derived : Base { int d; };      // 非 standard-layout → 非指针可互转
struct SLDerived : Base {};            // standard-layout 派生 → 指针可互转 = true
struct Other { int o; };
int main(){
  printf("%d %d %d %d\n", (int)std::is_pointer_interconvertible_base_of_v<Base, Derived>,
         (int)std::is_pointer_interconvertible_base_of_v<Base, SLDerived>,
         (int)std::is_pointer_interconvertible_base_of_v<Base, Other>,
         (int)std::is_pointer_interconvertible_base_of_v<Base, Base>);
}"""),
 ('11-types-is-pointer-interconvertible-with-class', 'std::is_pointer_interconvertible_with_class', 'P0466R5', '[page types/is_pointer_interconvertible_with_class] type trait is_pointer_interconvertible_with_class：首成员 &S::a 为真，第二成员 &S::b 为假；gcc==ftlc cc=0 run=0 输出一致(1 0)；clang 23.1.7 cc=1 因该 clang 无 __builtin_is_pointer_interconvertible_with_class（__has_builtin=0 实测，见 probe_clang_builtin.cpp），libstdc++16 按 __has_builtin 门控 → clang 组合限制，非 ftlc 差异',
  r"""#include <type_traits>
#include <cstdio>
struct S { int a; int b; };
int main(){
  bool a = std::is_pointer_interconvertible_with_class(&S::a);
  bool b = std::is_pointer_interconvertible_with_class(&S::b);
  printf("%d %d\n", (int)a, (int)b);
}"""),
 ('12-types-is-corresponding-member', 'std::is_corresponding_member', 'P0466R5', '[page types/is_corresponding_member] type trait is_corresponding_member：同偏移同型（&A::x,&B::p）为真，异偏移（&A::x,&B::q）为假；gcc==ftlc cc=0 run=0 输出一致(1 0)；clang 23.1.7 cc=1 因该 clang 无 __builtin_is_corresponding_member（__has_builtin=0 实测，见 probe_clang_builtin.cpp），libstdc++16 按 __has_builtin 门控 → clang 组合限制，非 ftlc 差异',
  r"""#include <type_traits>
#include <cstdio>
struct A { int x; int y; };
struct B { int p; int q; };
int main(){
  bool t = std::is_corresponding_member(&A::x, &B::p);
  bool f = std::is_corresponding_member(&A::x, &B::q);
  printf("%d %d\n", (int)t, (int)f);
}"""),
 ('13-types-remove-cvref', 'std::remove_cvref', 'P0550R2', '[page types/remove_cvref] type trait remove_cvref：const int& / volatile int&& / int[]',
  r"""#include <type_traits>
#include <cstdio>
int main(){
  printf("%d %d %d %d %d\n", (int)std::is_same_v<std::remove_cvref_t<const int&>, int>,
         (int)std::is_same_v<std::remove_cvref_t<volatile int&&>, int>,
         (int)std::is_same_v<std::remove_cvref_t<int[]>, int[]>,
         (int)std::is_same_v<std::remove_cvref_t<const int* const>, const int*>,
         (int)std::is_same_v<std::remove_cvref_t<const int(&)[3]>, int[3]>);
}"""),
 ('14-types-common-reference', 'std::common_reference', 'P0898R3', '[page types/common_reference] type trait common_reference：正例（int&/const int& → const int&，int/double → double，int&/int&& → const int&，int/long → long）三方同输出；负例 common_reference_t<A,B>（两个无关标准布局类，无公共引用类型 → common_reference<A,B> 无 type）gcc/clang 拒绝、ftlc 接受并得到占位类型 → DIFF（同 #731 common_type_t 家族，见 repro_min.cpp / dedup-search.txt）',
  r"""#include <type_traits>
#include <cstdio>
struct A { int a; };
struct B { int b; };
int main(){
  printf("%d %d %d %d %d\n",
         (int)std::is_same_v<std::common_reference_t<int&, const int&>, const int&>,
         (int)std::is_same_v<std::common_reference_t<int, double>, double>,
         (int)std::is_same_v<std::common_reference_t<int&, int&&>, const int&>,
         (int)std::is_same_v<std::common_reference_t<int, long>, long>,
         (int)std::is_same_v<std::common_reference_t<const int&, int&>, const int&>);
  using R = std::common_reference_t<A, B>;   // 无公共引用类型 → 应为替换失败（gcc/clang 拒绝）
  printf("bad_common_reference=%zu\n", sizeof(R));
}"""),
 ('15-types-type-identity', 'std::type_identity', 'P0887R1', '[page types/type_identity] type trait type_identity / type_identity_t：透传类型',
  r"""#include <type_traits>
#include <cstdio>
int main(){
  printf("%d %d\n", (int)std::is_same_v<std::type_identity<int>::type, int>,
         (int)std::is_same_v<std::type_identity_t<const int&>, const int&>);
}"""),
 ('16-types-common-reference-basic-spec', 'std::basic_common_reference (reference_wrapper)', 'P0898R3', '[page types/common_reference] common_reference 的 basic_common_reference 特化路径（reference_wrapper）：int& 与 reference_wrapper<int>& -> int&',
  r"""#include <type_traits>
#include <functional>
#include <cstdio>
int main(){
  printf("%d %d\n",
         (int)std::is_same_v<std::common_reference_t<int&, std::reference_wrapper<int>&>, int&>,
         (int)std::is_same_v<std::common_reference_t<const int&, std::reference_wrapper<int>&>, int>);
}"""),
 ('17-named-req-equality-comparable', 'named req EqualityComparable', 'N/A', '[page named_req/EqualityComparable] named requirement EqualityComparable：自定义 operator== 满足，无 == 类型不满足（经 std::equality_comparable）',
  r"""#include <concepts>
#include <cstdio>
struct S { int v; friend bool operator==(S a, S b) { return a.v == b.v; } };
struct N { int v; };
int main(){
  printf("%d %d %d\n", (int)std::equality_comparable<S>, (int)std::equality_comparable<int>,
         (int)std::equality_comparable<N>);
}"""),
 ('18-named-req-less-than-comparable', 'named req LessThanComparable', 'N/A', '[page named_req/LessThanComparable] named requirement LessThanComparable：全序运算符集合满足 std::totally_ordered，仅有 operator< 的类型不满足，int 满足',
  r"""#include <concepts>
#include <cstdio>
struct Full { int v;
  friend bool operator==(Full a, Full b) { return a.v == b.v; }
  friend bool operator!=(Full a, Full b) { return !(a == b); }
  friend bool operator<(Full a, Full b) { return a.v < b.v; }
  friend bool operator>(Full a, Full b) { return b < a; }
  friend bool operator<=(Full a, Full b) { return !(b < a); }
  friend bool operator>=(Full a, Full b) { return !(a < b); } };
struct OnlyLt { int v; friend bool operator<(OnlyLt a, OnlyLt b) { return a.v < b.v; } };
int main(){
  printf("%d %d %d\n", (int)std::totally_ordered<Full>, (int)std::totally_ordered<int>,
         (int)std::totally_ordered<OnlyLt>);
}"""),
 ('19-numeric-random-uniform-random-bit-generator', 'std::uniform_random_bit_generator', 'P0898R3', '[page numeric/random/uniform_random_bit_generator] concept uniform_random_bit_generator：自定义 URBG 与 std::mt19937 满足，int 不满足',
  r"""#include <concepts>
#include <random>
#include <cstdio>
struct G {
  using result_type = unsigned;
  static constexpr result_type min() { return 0; }
  static constexpr result_type max() { return 99; }
  result_type operator()() { s = (s * 7u + 1u) % 100u; return s; }
  static unsigned s;
};
unsigned G::s = 3;
struct Bad { using result_type = unsigned;
  static constexpr result_type min() { return 5; } static constexpr result_type max() { return 1; }
  result_type operator()() { return 0; } };
int main(){
  printf("%d %d %d %d\n", (int)std::uniform_random_bit_generator<G>,
         (int)std::uniform_random_bit_generator<std::mt19937>,
         (int)std::uniform_random_bit_generator<int>,
         (int)std::uniform_random_bit_generator<Bad>);
}"""),
 ('20-named-req-contiguous-iterator', 'named req ContiguousIterator', 'N/A', '[page named_req/ContiguousIterator] named requirement ContiguousIterator：vector<int>::iterator 满足（std::contiguous_iterator），list<int>::iterator 不满足',
  r"""#include <iterator>
#include <list>
#include <vector>
#include <cstdio>
int main(){
  printf("%d %d %d %d %d\n", (int)std::contiguous_iterator<std::vector<int>::iterator>,
         (int)std::contiguous_iterator<std::list<int>::iterator>,
         (int)std::contiguous_iterator<int*>,
         (int)std::contiguous_iterator<const int*>,
         (int)std::contiguous_iterator<std::vector<int>::const_iterator>);
}"""),
]
