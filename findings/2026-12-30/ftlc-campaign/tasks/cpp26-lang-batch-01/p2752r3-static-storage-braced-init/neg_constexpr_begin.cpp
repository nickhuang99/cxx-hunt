#include <initializer_list>
// probe: constexpr backing array is allowed; ftlc cannot evaluate static_assert on il.begin() (known #888 family, warning only)
constexpr std::initializer_list<int> il = {1, 2, 3};
static_assert(il.begin()[1] == 2);
int main() { return 0; }
