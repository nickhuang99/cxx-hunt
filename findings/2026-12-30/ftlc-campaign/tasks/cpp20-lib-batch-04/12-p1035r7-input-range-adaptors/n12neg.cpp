#include <ranges>
#include <sstream>
int main(){ std::istringstream in("1"); auto v = std::views::istream<int>(in); (void)v; return 0; }
