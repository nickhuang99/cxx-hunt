// header <filesystem> (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/filesystem.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path p("a/b.txt"); printf("%s %d\n", p.filename().string().c_str(), (int)p.has_extension()); return 0; }
