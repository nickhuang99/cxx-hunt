#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    fs::path p = "/etc/hostname";
    bool reg = fs::is_regular_file(p, ec);
    std::printf("regular=%d exists=%d\n", (int)reg, (int)fs::exists(p, ec));
    std::printf("missing=%d\n", (int)fs::exists("/no/such/path/xyz", ec));
    return 0;
}
