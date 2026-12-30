// 10-perm-options — std::filesystem::perm_options enum + permissions() behaviors
#include <filesystem>
#include <cstdio>
#include <fstream>
namespace fs = std::filesystem;
static int mode_of(const char* f){ auto st = fs::status(f); return (int)((st.permissions() & fs::perms::owner_read) != fs::perms::none) +
                                         2*(int)((st.permissions() & fs::perms::owner_write) != fs::perms::none) +
                                         4*(int)((st.permissions() & fs::perms::owner_exec) != fs::perms::none); }
int main(){
  std::error_code ec;
  { std::ofstream o("f.txt"); o << "x"; }
  fs::permissions("f.txt", fs::perms::owner_read | fs::perms::owner_write, fs::perm_options::replace, ec);
  std::printf("replace mode=%d ec=%d\n", mode_of("f.txt"), ec.value());
  fs::permissions("f.txt", fs::perms::owner_exec, fs::perm_options::add, ec);
  std::printf("add mode=%d ec=%d\n", mode_of("f.txt"), ec.value());
  fs::permissions("f.txt", fs::perms::owner_write, fs::perm_options::remove, ec);
  std::printf("remove mode=%d ec=%d\n", mode_of("f.txt"), ec.value());
  // options combine: replace|nofollow is what? (nofollow + replace allowed: affects symlink itself)
  std::printf("opt_union=%d\n", (int)(fs::perm_options::replace != fs::perm_options::add));
  fs::create_symlink("f.txt", "l", ec);
  fs::permissions("l", fs::perms::owner_read | fs::perms::owner_write | fs::perms::owner_exec, fs::perm_options::replace, ec);
  auto st = fs::status("f.txt");
  std::printf("followed=%d ec=%d\n", (int)((st.permissions() & fs::perms::owner_exec) != fs::perms::none), ec.value());
  fs::permissions("l", fs::perms::owner_read | fs::perms::owner_write, fs::perm_options::replace | fs::perm_options::nofollow, ec);
  auto st2 = fs::status("f.txt");
  std::printf("nofollow_target_unchanged=%d ec=%d\n", (int)((st2.permissions() & fs::perms::owner_exec) != fs::perms::none), ec.value());
  // bitmask ops on perm_options
  fs::perm_options po = fs::perm_options::add | fs::perm_options::nofollow;
  std::printf("po=%d\n", (int)((po & fs::perm_options::add) != fs::perm_options::add ? 0 : 1));
  return 0;
}
