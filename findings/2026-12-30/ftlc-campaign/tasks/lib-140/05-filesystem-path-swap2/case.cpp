#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main() {
    fs::path a = "one", b = "two";
    swap(a, b);
    std::printf("a=%s b=%s\n", a.string().c_str(), b.string().c_str());
    return 0;
}
