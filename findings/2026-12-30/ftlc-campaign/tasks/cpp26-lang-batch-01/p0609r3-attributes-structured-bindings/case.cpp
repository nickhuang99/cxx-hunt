#include <cstdio>
#include <utility>
// P0609R3: each identifier in a structured-binding list may carry an attribute-specifier-seq.
int main() {
    auto [a [[maybe_unused]], b] = std::pair{1, 2};
    auto [c [[deprecated("old")]], d] = std::pair{3, 4};
    printf("%d %d %d %d\n", a, b, c, d);
    return 0;
}
