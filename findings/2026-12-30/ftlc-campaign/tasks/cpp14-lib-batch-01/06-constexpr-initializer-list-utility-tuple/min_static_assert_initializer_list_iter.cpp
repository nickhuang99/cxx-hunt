#include <initializer_list>
constexpr std::initializer_list<int> il = {1, 2, 3};
static_assert(il.begin() + 1 == il.end() - 1, "should be FALSE: 1 != 2");
int main() { return 0; }
