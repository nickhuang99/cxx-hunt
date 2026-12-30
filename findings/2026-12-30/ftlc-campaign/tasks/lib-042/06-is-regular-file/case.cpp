// std::filesystem::is_regular_file (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/is_regular_file.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ std::error_code ec; bool r = fs::is_regular_file(fs::path("/"), ec);
  printf("%d %d\n", (int)r, (int)(bool)ec); return 0; }
