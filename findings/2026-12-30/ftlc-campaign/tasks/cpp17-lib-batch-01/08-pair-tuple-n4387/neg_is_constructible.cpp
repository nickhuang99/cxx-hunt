// The type-trait form of the same defect: std::is_constructible must be false under C++17.
#include <tuple>
#include <utility>
#include <type_traits>
static_assert(!std::is_constructible<std::pair<int, int>, std::tuple<int, int>>::value,
              "C++17: pair has no constructor from tuple (added C++23 P2321R2)");
int main() { return 0; }
