#include <variant>
#include <string>
#include <cstdio>
int main() {
    std::variant<int, std::string> v = 5;
    std::printf("idx=%d val=%d\n", v.index(), std::get<int>(v));
    v = std::string("hi");
    std::printf("idx=%d val=%s\n", v.index(), std::get<std::string>(v).c_str());
    return 0;
}
