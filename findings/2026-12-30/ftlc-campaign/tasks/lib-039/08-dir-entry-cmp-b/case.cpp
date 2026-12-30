// directory_entry ordering (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/directory_entry/operator_cmp.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::directory_entry a(fs::path("a")), b(fs::path("b"));
  printf("%d %d %d\n", (int)(a<b), (int)(b<a), (int)(a<=b)); return 0; }
