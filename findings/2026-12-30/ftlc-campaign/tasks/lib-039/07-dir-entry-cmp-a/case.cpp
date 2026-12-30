// directory_entry comparison (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/directory_entry/operator_cmp.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::directory_entry a(fs::path("x/y")), b(fs::path("x/y")), c(fs::path("x/z"));
  printf("%d %d\n", (int)(a==b), (int)(a==c)); return 0; }
