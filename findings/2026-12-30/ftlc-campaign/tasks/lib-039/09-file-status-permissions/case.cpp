// file_status::permissions (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/file_status/permissions.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::file_status s(fs::file_type::regular, fs::perms::owner_read);
  s.permissions(fs::perms::owner_read | fs::perms::owner_write);
  printf("%d %d\n", (int)((s.permissions() & fs::perms::owner_write) != fs::perms::none), (int)((s.permissions() & fs::perms::group_read) != fs::perms::none)); return 0; }
