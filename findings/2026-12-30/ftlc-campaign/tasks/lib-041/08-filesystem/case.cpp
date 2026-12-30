// Filesystem library (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem.html
#include <filesystem>
#include <cstdio>
#include <string>
namespace fs = std::filesystem;
int main(){ fs::path p("/a/b/c.tar.gz");
  printf("%s %s %s\n", p.filename().string().c_str(), p.stem().string().c_str(), p.extension().string().c_str()); return 0; }
