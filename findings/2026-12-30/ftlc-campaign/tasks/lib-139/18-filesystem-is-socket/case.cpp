#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    std::printf("sock=%d dir_sock=%d\n",
        (int)fs::is_socket("/etc/hostname", ec), (int)fs::is_socket("/tmp", ec));
    return 0;
}
