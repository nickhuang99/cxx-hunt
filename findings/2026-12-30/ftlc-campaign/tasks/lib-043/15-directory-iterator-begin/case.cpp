// directory_iterator::begin (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/directory_iterator/begin.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ std::error_code ec; fs::directory_iterator it(fs::path("/proc/self/fd"), ec);
  bool ok = !ec; int n = 0; if (ok && it != fs::directory_iterator()) n = 1;
  printf("%d %d\n", (int)ok, n); return 0; }
