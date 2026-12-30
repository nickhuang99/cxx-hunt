// std::hash<std::filesystem::path> (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/path/hash.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path a("x/y"), b("x/y"), c("x/z"); std::hash<fs::path> h;
  printf("%d %d\n", (int)(h(a) == h(b)), (int)(h(a) == h(c))); return 0; }
