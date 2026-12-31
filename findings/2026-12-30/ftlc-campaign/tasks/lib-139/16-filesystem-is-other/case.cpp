#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    std::printf("other=%d\n", (int)fs::is_other("/etc/hostname", ec));
    std::printf("missing=%d\n", (int)fs::is_other("/no/such", ec));
    return 0;
}
