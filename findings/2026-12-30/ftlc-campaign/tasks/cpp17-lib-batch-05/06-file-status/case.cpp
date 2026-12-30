// 06-file-status — std::filesystem::file_status
#include <filesystem>
#include <fstream>
#include <cstdio>
namespace fs = std::filesystem;
int main(){
  fs::file_status st;
  std::printf("default=%d,%d\n", (int)st.type(), (int)st.permissions());
  fs::file_status st2(fs::file_type::regular, fs::perms::owner_read | fs::perms::owner_write);
  std::printf("type=%d perm=%d\n", (int)(st2.type() == fs::file_type::regular), (int)(st2.permissions() == (fs::perms::owner_read | fs::perms::owner_write)));
  st2.type(fs::file_type::directory);
  st2.permissions(fs::perms::none);
  std::printf("set=%d %d\n", (int)(st2.type() == fs::file_type::directory), (int)(st2.permissions() == fs::perms::none));
  { std::ofstream o("f.txt"); o << "hi"; }
  std::error_code ec;
  auto s = fs::status("f.txt", ec);
  auto ss = fs::symlink_status("f.txt", ec);
  std::printf("status=%d ec=%d sym=%d\n", (int)(s.type() == fs::file_type::regular), ec.value(), (int)(ss.type() == fs::file_type::regular));
  fs::create_directory("d", ec);
  std::printf("dir=%d\n", (int)(fs::status("d", ec).type() == fs::file_type::directory));
  auto miss = fs::status("missing_x", ec);
  std::printf("missing type_nf=%d ec=%d\n", (int)(miss.type() == fs::file_type::not_found), ec.value());
  ec.clear();
  fs::create_symlink("f.txt", "l", ec);
  auto ls = fs::symlink_status("l", ec);
  auto ls_target = fs::status("l", ec);
  std::printf("sym=%d target=%d\n", (int)(ls.type() == fs::file_type::symlink), (int)(ls_target.type() == fs::file_type::regular));
  // helpers
  std::printf("exists=%d isreg=%d isdir=%d isother=%d known=%d\n",
              (int)fs::exists(s), (int)fs::is_regular_file(s), (int)fs::is_directory(s),
              (int)fs::is_other(s), (int)fs::status_known(s));
  std::printf("isother_dir=%d\n", (int)fs::is_other(fs::status("d", ec)));
  return 0;
}
