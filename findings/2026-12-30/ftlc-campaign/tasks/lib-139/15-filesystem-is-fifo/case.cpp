#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    std::printf("fifo_regular=%d fifo_end=%d\n",
        (int)fs::is_fifo("/etc/hostname", ec), (int)fs::is_fifo("/tmp", ec));
    return 0;
}
