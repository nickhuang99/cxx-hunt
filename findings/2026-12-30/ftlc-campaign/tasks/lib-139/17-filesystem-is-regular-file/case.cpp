#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    std::printf("reg=%d dir_reg=%d\n",
        (int)fs::is_regular_file("/etc/hostname", ec), (int)fs::is_regular_file("/tmp", ec));
    return 0;
}
