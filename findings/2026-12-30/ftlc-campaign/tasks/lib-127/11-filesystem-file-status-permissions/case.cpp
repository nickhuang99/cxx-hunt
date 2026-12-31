#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){
  fs::file_status s{fs::file_type::regular};
  s.permissions(fs::perms::owner_read | fs::perms::owner_write);
  auto p = s.permissions();
  std::printf("%d %d\n", (p & fs::perms::owner_read) != fs::perms::none ? 1 : 0,
                          (p & fs::perms::others_exec) != fs::perms::none ? 1 : 0);
  return 0;
}
