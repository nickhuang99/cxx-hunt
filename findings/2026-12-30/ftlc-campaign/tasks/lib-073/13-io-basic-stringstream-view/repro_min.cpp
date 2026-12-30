// <string_view> / std::string_view is C++17 (P0254R2); under -std=c++11 gcc/clang reject, ftlc accepts
#include <string_view>
#include <cstdio>
int main() {
    std::string_view v("abc");
    std::printf("%zu\n", v.size());
    return 0;
}
