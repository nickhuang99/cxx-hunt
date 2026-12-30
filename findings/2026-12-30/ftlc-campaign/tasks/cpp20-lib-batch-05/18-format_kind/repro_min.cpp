#include <format>
#include <vector>
int main() { constexpr auto k = std::format_kind<std::vector<int>>; (void)k; return 0; }
