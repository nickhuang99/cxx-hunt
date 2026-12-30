#include <optional>
#include <cstdio>
int main(){ std::optional<int> o(42); std::printf("%d\n", *o.transform([](int& x) -> int& { return x; })); }
