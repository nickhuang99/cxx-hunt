#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    fs::path a = "abc/def", b = "abc/def", c = "abc";
    std::printf("same=%d diff=%d\n", (int)(fs::hash_value(a) == fs::hash_value(b)), (int)(fs::hash_value(a) != fs::hash_value(c)));
    return 0;
}
