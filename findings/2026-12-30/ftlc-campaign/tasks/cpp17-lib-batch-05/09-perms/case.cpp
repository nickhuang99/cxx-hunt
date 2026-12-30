// 09-perms — std::filesystem::perms enum + bitmask ops
#include <filesystem>
#include <cstdio>
#include <fstream>
namespace fs = std::filesystem;
int main(){
  std::printf("none=%d\n", (int)(fs::perms::none == std::filesystem::perms::none));
  fs::perms all = fs::perms::owner_all | fs::perms::group_all | fs::perms::others_all;
  std::printf("alias=%d union_eq=%d\n", (int)(fs::perms::all == all), (int)((fs::perms::owner_read & fs::perms::owner_all) != fs::perms::none));
  std::printf("bits=%d %d\n", (int)((fs::perms::owner_exec & fs::perms::group_exec) == fs::perms::none),
              (int)((fs::perms::owner_read | fs::perms::owner_write) != fs::perms::owner_read));
  // operator~ / ^ / &= / |= / ^=
  fs::perms p = fs::perms::all;
  p &= ~fs::perms::others_write;
  std::printf("cleared=%d\n", (int)((p & fs::perms::others_write) == fs::perms::none));
  p |= fs::perms::owner_exec; p ^= fs::perms::group_exec;
  std::printf("set=%d xor=%d\n", (int)((p & fs::perms::owner_exec) != fs::perms::none), (int)((p & fs::perms::group_exec) == fs::perms::none));
  // apply to a file
  std::error_code ec;
  { std::ofstream o("f.txt"); o << "x"; }
  fs::permissions("f.txt", fs::perms::owner_read | fs::perms::owner_write, fs::perm_options::replace, ec);
  auto st = fs::status("f.txt");
  std::printf("ec=%d applied=%d has_w=%d no_x=%d\n", ec.value(),
              (int)((st.permissions() & fs::perms::owner_read) != fs::perms::none),
              (int)((st.permissions() & fs::perms::owner_write) != fs::perms::none),
              (int)((st.permissions() & fs::perms::owner_exec) == fs::perms::none));
  // unknown bits preserved? (symlink perms unknown)
  fs::create_symlink("f.txt", "l", ec);
  auto ls = fs::symlink_status("l");
  std::printf("sym_perm_unknown=%d\n", (int)(ls.permissions() == fs::perms::unknown));
  std::printf("value_check=%d\n", (int)(static_cast<unsigned>(fs::perms::owner_read) < static_cast<unsigned>(fs::perms::owner_write)));
  return 0;
}
