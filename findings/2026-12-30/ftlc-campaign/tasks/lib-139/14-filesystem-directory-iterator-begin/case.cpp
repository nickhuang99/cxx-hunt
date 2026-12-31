#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::error_code ec;
    fs::directory_iterator it = fs::directory_iterator("/tmp", ec);
    std::printf("ec=%d is_end=%d\n", (int)ec.value(), (int)(it == fs::end(it)));
    return 0;
}
