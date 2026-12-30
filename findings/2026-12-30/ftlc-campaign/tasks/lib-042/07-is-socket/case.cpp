// std::filesystem::is_socket (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/is_socket.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ std::error_code ec; bool r = fs::is_socket(fs::path("/no/such/ftlc"), ec);
  printf("%d %d\n", (int)r, (int)(bool)ec); return 0; }
