// filesystem::path comparison (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/path/operator_cmp.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path a("ab"), b("b"); printf("%d %d\n", (int)(a<b), (int)(a==fs::path("ab"))); return 0; }
