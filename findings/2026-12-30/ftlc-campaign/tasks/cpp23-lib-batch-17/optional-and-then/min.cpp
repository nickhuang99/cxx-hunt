#include <optional>
#include <cstdio>
int main(){ std::optional<int> o(42); auto r = o.and_then([](int x){ return x; }); std::printf("%d\n", r); }
