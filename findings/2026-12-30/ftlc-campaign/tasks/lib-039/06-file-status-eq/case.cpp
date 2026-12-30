// file_status::operator== (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem/file_status/operator==.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::file_status s1(fs::file_type::regular, fs::perms::owner_read), s2(fs::file_type::regular, fs::perms::owner_read), s3(fs::file_type::directory);
  printf("%d %d\n", (int)(s1==s2), (int)(s1==s3)); return 0; }
