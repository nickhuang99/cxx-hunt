// std::filesystem::status_known (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/status_known.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::file_status a(fs::file_type::regular), b(fs::file_type::none), c;
  printf("%d %d %d\n", (int)fs::status_known(a), (int)fs::status_known(b), (int)fs::status_known(c)); return 0; }
