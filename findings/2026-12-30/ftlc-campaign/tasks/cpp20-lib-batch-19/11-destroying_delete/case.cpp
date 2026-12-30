// 11-destroying_delete — destroying_delete / destroying_delete_t  (P0722R3)
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <new>
#include <cstdio>
#include <cstddef>
#include <type_traits>
static int dtor_calls = 0, dd_calls = 0;
struct Base { virtual ~Base() { std::printf("base_dtor "); }
    void operator delete(Base* p, std::destroying_delete_t) { std::printf("base_dd "); p->~Base(); ::operator delete(p); } };
struct S : Base {
    int v;
    explicit S(int x): v(x) {}
    ~S() { ++dtor_calls; std::printf("dtor "); }
    void operator delete(S* p, std::destroying_delete_t) {
        ++dd_calls;
        std::printf("dd "); p->~S(); ::operator delete(p);
    }
};
int main() {
    S* s = new S(4);
    delete s;
    std::printf("calls=%d,%d\n", dtor_calls, dd_calls);
    static_assert(std::is_same_v<std::destroying_delete_t, std::remove_cv_t<decltype(std::destroying_delete)>>);
    Base* b = new S(5);
    delete b;
    std::printf("done\n");
}
