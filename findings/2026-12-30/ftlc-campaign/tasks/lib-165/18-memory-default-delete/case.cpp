#include <memory>
#include <cstdio>
struct S { static int live; S() { ++live; } ~S() { --live; } };
int S::live = 0;
int main() {
    { std::unique_ptr<S> p(new S); std::printf("live=%d\n", S::live); }
    std::default_delete<S> d;
    S* raw = new S; d(raw);
    std::printf("after=%d\n", S::live);
    return 0;
}
