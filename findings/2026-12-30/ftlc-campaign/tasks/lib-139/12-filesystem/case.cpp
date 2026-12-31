#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    fs::path p = "/a/b/c.txt";
    std::printf("name=%s ext=%s parent=%s\n", p.filename().string().c_str(), p.extension().string().c_str(), p.parent_path().string().c_str());
    std::printf("empty=%d\n", (int)fs::path("").empty());
    return 0;
}
