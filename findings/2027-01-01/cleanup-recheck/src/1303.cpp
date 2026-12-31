#include <string>
constexpr int f() { std::string s = "ab"; return (int)s[5]; }
static_assert(f() == 0);
int main() { return 0; }
