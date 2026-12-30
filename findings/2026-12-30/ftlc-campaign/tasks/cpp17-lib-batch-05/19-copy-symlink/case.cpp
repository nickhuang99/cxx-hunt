// 19-copy-symlink — std::filesystem::copy_symlink
#include <filesystem>
#include <fstream>
#include <cstdio>
namespace fs = std::filesystem;
int main(){
  std::error_code ec;
  { std::ofstream o("f.txt"); o << "hi"; }
  fs::create_symlink("f.txt", "s1", ec);
  std::printf("create_ec=%d is_sym=%d\n", ec.value(), (int)fs::is_symlink("s1"));
  // copy symlink to another name
  fs::copy_symlink("s1", "s2", ec);
  std::printf("copy_ec=%d is_sym=%d target=%s\n", ec.value(), (int)fs::is_symlink("s2"), fs::read_symlink("s2", ec).string().c_str());
  std::printf("readable=%d\n", (int)(fs::file_size("s2") == 2));
  // directory symlink
  fs::create_directory("d", ec);
  fs::create_directory_symlink("d", "sd", ec);
  std::error_code e2;
  fs::copy_symlink("sd", "sd2", e2);
  std::printf("dirsym_ec=%d is_sym=%d is_dir=%d\n", e2.value(), (int)fs::is_symlink("sd2"), (int)fs::is_directory(fs::status("sd2")));
  // copy_symlink of a regular file -> error (not a symlink)
  std::error_code e3;
  fs::copy_symlink("f.txt", "badcopy", e3);
  std::printf("nonsym_ec=%d created=%d\n", (int)(e3.value() != 0), (int)fs::exists("badcopy"));
  // destination exists -> error
  std::error_code e4;
  fs::copy_symlink("s1", "s2", e4);
  std::printf("exists_ec=%d\n", (int)(e4.value() != 0));
  // missing source -> error
  std::error_code e5;
  fs::copy_symlink("nope_xyz", "bad2", e5);
  std::printf("missing_ec=%d\n", (int)(e5.value() != 0));
  // throwing overload
  bool threw = false;
  try { fs::copy_symlink("nope_xyz", "bad3"); } catch (const fs::filesystem_error&) { threw = true; }
  std::printf("threw=%d\n", (int)threw);
  return 0;
}
