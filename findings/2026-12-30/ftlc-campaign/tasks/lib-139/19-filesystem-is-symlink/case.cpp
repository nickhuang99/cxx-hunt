#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    std::printf("sym=%d regular_sym=%d\n",
        (int)fs::is_symlink("/etc/hostname", ec), (int)fs::is_symlink("/etc", ec));
    return 0;
}
