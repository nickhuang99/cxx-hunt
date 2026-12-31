#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    fs::path p = "a";
    p /= "b";
    p = p / "c.txt";
    std::printf("%s\n", p.string().c_str());
    fs::path abs = "/root";
    std::printf("abs=%s\n", (abs / "/etc/x").string().c_str());
    return 0;
}
