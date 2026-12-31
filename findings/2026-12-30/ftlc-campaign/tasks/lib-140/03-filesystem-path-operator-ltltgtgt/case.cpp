#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    fs::path p = "dir/file";
    std::printf("slash=%d raw=%s\n", (int)(p.begin()->string() == "dir"), p.relative_path().string().c_str());
    fs::path q;
    q /= "a"; q /= "b";
    std::printf("q=%s\n", q.string().c_str());
    std::printf("cmp=%d\n", (int)(q == fs::path("a/b")));
    (void)(p < q);
    return 0;
}
