// std::filesystem::u8path (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/path/u8path.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path p = fs::u8path("a/b.txt"); fs::path q = fs::u8path(std::string("c\xc3\xa9"));
  printf("%s %zu\n", p.filename().string().c_str(), q.native().size()); return 0; }
