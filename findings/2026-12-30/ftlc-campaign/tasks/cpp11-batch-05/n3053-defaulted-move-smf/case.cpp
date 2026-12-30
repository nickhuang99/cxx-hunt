// N3053 Defaulted move special member functions (C++11): a defaulted move ctor/assign
// is implicitly defined and performs memberwise move; it is NOT deleted when there is
// no user-declared copy op / dtor; a user-declared copy ctor suppresses the move ctor.
#include <cstdio>
#include <utility>
#include <type_traits>
#include <string>

struct HasMove {
    int a; std::string s;
    HasMove(int a_, const char* s_) : a(a_), s(s_) {}
    HasMove(HasMove&& o) = default;              // defaulted move ctor
    HasMove& operator=(HasMove&& o) = default;   // defaulted move assignment
    HasMove(const HasMove&) = delete;            // suppress copy -> move is used
};
// move-only trait
struct OnlyMove { OnlyMove() = default; OnlyMove(OnlyMove&&) = default; OnlyMove& operator=(OnlyMove&&) = default; };

// A class with a user-declared copy ctor has NO implicit move ctor (C++11 [class.copy]p9)
struct CopyDeclared {
    CopyDeclared() {}
    CopyDeclared(const CopyDeclared&) {}
};
int main() {
    static_assert(std::is_move_constructible<HasMove>::value, "HasMove must be move-constructible");
    static_assert(!std::is_copy_constructible<HasMove>::value, "HasMove copy deleted");
    static_assert(std::is_move_constructible<OnlyMove>::value, "OnlyMove");
    static_assert(std::is_move_assignable<OnlyMove>::value, "OnlyMove assign");
    std::printf("traits ok\n");
    HasMove h(42, "hello-world-string");  // moved-from std::string must be left valid
    HasMove m(std::move(h));
    std::printf("m=%d s=%s\n", m.a, m.s.c_str());
    std::printf("after-move-valid=%d\n", (int)(h.s.size() <= 12));
    HasMove t(1, "x"); t = std::move(m);
    std::printf("t=%d s=%s\n", t.a, t.s.c_str());
    return 0;
}
