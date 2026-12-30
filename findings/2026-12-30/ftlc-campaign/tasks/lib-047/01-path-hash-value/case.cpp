// filesystem::path::hash_value (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/path/hash_value.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path a("a/b"), b("a/b"); std::hash<fs::path> h; printf("%d\n", (int)(h(a)==h(b))); return 0; }
