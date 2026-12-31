#include <filesystem>
#include <string>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    std::string s = "dir/f.txt";
    fs::path p = fs::u8path(s.begin(), s.end());
    fs::path q = fs::u8path("x/y");
    std::printf("p=%s q=%s\n", p.string().c_str(), q.string().c_str());
    return 0;
}
