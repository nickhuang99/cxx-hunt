// filesystem::path comparison (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/path/operator_cmp.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path a("a/b"), b("a/b"), c("a/c");
  printf("%d %d %d %d\n", (int)(a==b), (int)(a!=c), (int)(a<c), (int)(c<=a)); return 0; }
