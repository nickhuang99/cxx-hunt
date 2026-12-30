// P2166R1 negative probe: string_view from nullptr must be a compile-time error
#include <string_view>
int main() { std::string_view v(nullptr); return (int)v.size(); }
