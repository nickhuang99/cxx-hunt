// Filesystem library (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path p("a/./b/../c"); printf("%s %d\n", p.lexically_normal().string().c_str(), (int)p.is_absolute()); return 0; }
