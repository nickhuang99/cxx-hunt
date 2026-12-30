// directory_entry::status (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/directory_entry/status.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ std::error_code ec; fs::directory_entry e(fs::path("/no/such/path/ftlc"));
  fs::file_status st = e.status(ec);
  printf("%d %d\n", (int)(st.type() == fs::file_type::not_found), (int)(bool)ec); return 0; }
