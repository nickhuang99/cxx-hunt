#include <optional>
#include <string>
#include <cstdio>
int main() {
    auto a = std::make_optional(5);
    auto b = std::make_optional<std::string>("hi");
    std::printf("a=%d b=%s has=%d\n", *a, b->c_str(), (int)a.has_value());
    return 0;
}
