#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    fs::path a = "a/b", b = "a/b", c = "a/c";
    std::printf("eq=%d ne=%d lt=%d le=%d gt=%d\n",
        (int)(a == b), (int)(a != c), (int)(a < c), (int)(a <= b), (int)(c > a));
    return 0;
}
