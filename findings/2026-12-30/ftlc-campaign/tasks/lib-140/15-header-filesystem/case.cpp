#include <filesystem>
#include <cstdio>
int main() {
    std::filesystem::path p("a/b");
    std::printf("has_root=%d name=%s\n", (int)p.has_root_path(), p.filename().string().c_str());
    return 0;
}
