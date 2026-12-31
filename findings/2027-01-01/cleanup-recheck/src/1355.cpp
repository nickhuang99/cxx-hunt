#include <expected>
#include <concepts>
struct NoEq {};
static_assert(!std::equality_comparable<std::expected<NoEq, int>>);
int main() { return 0; }
