#include <filesystem>
#include <functional>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::hash<fs::path> h;
    fs::path a = "/tmp/x", b = "/tmp/" "x", c = "/tmp/y";
    std::printf("same=%d diff=%d\n", (int)(h(a) == h(b)), (int)(h(a) != h(c)));
    return 0;
}
