#include <expected>
#include <concepts>
struct NoEq { int v; bool operator==(const NoEq&) const = delete; };
static_assert(!std::equality_comparable<std::expected<NoEq, int>>); // P3379R0: operators are constrained
int main() {}
