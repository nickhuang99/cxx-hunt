// N3638 — decltype(auto) and return type deduction for normal functions (C++14).
#include <cstdio>
#include <type_traits>

struct S { int x; };

decltype(auto) deref(int* p) { return *p; }          // *p is parenthesized? no: *p is an expression -> int&
decltype(auto) paren(int& v) { return (v); }         // parenthesized id-expression -> int&
decltype(auto) name(int v) { return v; }             // unparenthesized id-expression -> declared type int
decltype(auto) val(int v) { return v + 1; }          // int
decltype(auto) member_ref(S& s) { return (s.x); }    // lvalue expression -> int&
decltype(auto) member_val(S& s) { return s.x; }      // unparenthesized member access -> int (decltype rule)

auto add(int a, int b) { return a + b; }             // deduced int
auto to_double(int a) { return a * 1.5; }            // deduced double
auto choose(bool b) { return b ? S{1} : S{2}; }      // deduced S
template <class T> auto mul(T a, T b) { return a * b; }
auto lambda_ret() { return [](int x) { return x * 2; }(21); }
auto trailing(int x) -> decltype(x + 1) { return x + 1; }
auto deduce_addr(int& v) { return &v; }              // int*

int main() {
    static_assert(std::is_same<decltype(deref((int*)0)), int&>::value, "deref -> int&");
    static_assert(std::is_same<decltype(paren(*(int*)0)), int&>::value, "paren -> int&");
    static_assert(std::is_same<decltype(name(0)), int>::value, "name -> int");
    static_assert(std::is_same<decltype(val(1)), int>::value, "val -> int");
    static_assert(std::is_same<decltype(add(1, 2)), int>::value, "add -> int");
    static_assert(std::is_same<decltype(to_double(1)), double>::value, "to_double -> double");
    static_assert(std::is_same<decltype(mul(2, 3)), int>::value, "mul<int> -> int");
    static_assert(std::is_same<decltype(mul(2.0, 3.0)), double>::value, "mul<double> -> double");
    static_assert(std::is_same<decltype(deduce_addr(*(int*)0)), int*>::value, "deduce_addr -> int*");
    int i = 5;
    static_assert(std::is_same<decltype(member_ref(*(S*)0)), int&>::value, "member_ref -> int&");
    static_assert(std::is_same<decltype(member_val(*(S*)0)), int>::value, "member_val -> int");
    int& ri = deref(&i); ri = 9;
    int& rp = paren(i); rp += 1;
    int copy = name(i); copy = 100;
    S s{5};
    member_ref(s) = 77;
    int mv = member_val(s) + 0;
    std::printf("i=%d add=%d to_double=%.1f choose=%d lambda=%d trail=%d s.x=%d mv=%d\n",
                i, add(2, 3), to_double(2), choose(true).x, lambda_ret(), trailing(1), s.x, mv);
    return 0;
}
