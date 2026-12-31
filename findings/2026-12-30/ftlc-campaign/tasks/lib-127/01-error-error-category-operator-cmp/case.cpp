#include <system_error>
#include <cstdio>
struct A : std::error_category { const char* name() const noexcept override { return "A"; } };
struct B : std::error_category { const char* name() const noexcept override { return "B"; } };
int main(){ A a, a2; B b; std::printf("%d %d\n", a == a2 ? 1 : 0, a == b ? 1 : 0); return 0; }
