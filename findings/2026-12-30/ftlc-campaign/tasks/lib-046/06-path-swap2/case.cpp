// std::swap(std::filesystem::path) (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/path/swap2.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path a("x"), b("y/z"); swap(a, b); printf("%s %s\n", a.string().c_str(), b.string().c_str()); return 0; }
