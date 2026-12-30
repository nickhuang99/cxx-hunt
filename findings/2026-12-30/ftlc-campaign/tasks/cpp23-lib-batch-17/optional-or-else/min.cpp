#include <optional>
#include <cstdio>
int main(){ std::optional<int> o, f(42); auto r = o.or_else([&]() -> std::optional<int>& { return f; }); std::printf("%d\n", *r); }
