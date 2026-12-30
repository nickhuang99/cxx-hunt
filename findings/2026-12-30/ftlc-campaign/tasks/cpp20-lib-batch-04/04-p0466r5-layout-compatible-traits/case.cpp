// P0466R5 Layout-compatibility and pointer-interconvertibility traits
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_layout_compatible.html
// Why: let generic code test layout-compatibility / common-initial-sequence and base pointer-interconvertibility.
#include <type_traits>
#include <cstdio>
#include <cstddef>

struct A { int x; char y; };
struct B { int a; char b; };           // layout-compatible with A
struct C { char c; int x; };            // reordered: not layout-compatible
struct Base {};                            // empty base
struct Derived : Base { int w; };          // standard-layout: base has NO data members -> pointer-interconvertible
struct DataBase { int v; };
struct NotInter : DataBase { int w; };     // base has data + derived has data -> not standard-layout -> false
struct NonStd : Base { int w; private: int p; }; // non-standard-layout -> false

struct Common { int a; int b; };
struct P1 { int a; int b; int c; };
struct P2 { int a; double d; };
struct P3 { int x; int y; };

static_assert(std::is_layout_compatible_v<A, B>);
static_assert(!std::is_layout_compatible_v<A, C>);
static_assert(std::is_pointer_interconvertible_base_of_v<Base, Derived>);
static_assert(!std::is_pointer_interconvertible_base_of_v<Base, NonStd>);
static_assert(!std::is_pointer_interconvertible_base_of_v<DataBase, NotInter>);
static_assert(std::is_pointer_interconvertible_base_of_v<Base, Base>);

int main() {
    int a=1,b=2;
    Common c{1,2};
    Derived d; d.w = 6;
    printf("%d %d %d %d %d %d\n",
           (int)std::is_layout_compatible_v<A,B>,
           (int)std::is_layout_compatible_v<A,C>,
           (int)std::is_pointer_interconvertible_base_of_v<Base,Derived>,
           (int)std::is_pointer_interconvertible_base_of_v<Base,NonStd>,
           (int)std::is_pointer_interconvertible_base_of_v<DataBase,NotInter>,
           (int)std::is_pointer_interconvertible_base_of_v<Base,Base>);
    // is_corresponding_member (P0466R5) — only usable when the library provides the builtin
#ifdef HAS_CORR_MEMBER
    printf("corr=%d %d %d\n",
           (int)std::is_corresponding_member(&P1::a, &Common::a),
           (int)std::is_corresponding_member(&P1::b, &Common::b),
           (int)std::is_corresponding_member(&P1::a, &Common::b));
#endif
    // boundary: data base + derived data -> base subobject NOT at a valid pointer-interconvertible position
    NotInter ni; ni.v = 5; ni.w = 6;
    printf("b_off=%zu\n", (size_t)((char*)static_cast<DataBase*>(&ni) - (char*)&ni));
    (void)a;(void)b;(void)c;
    return 0;
}
