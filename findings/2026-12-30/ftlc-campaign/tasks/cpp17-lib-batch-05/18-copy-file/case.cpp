// 18-copy-file — std::filesystem::copy_file
#include <filesystem>
#include <fstream>
#include <cstdio>
#include <chrono>
#include <thread>
namespace fs = std::filesystem;
int main(){
  std::error_code ec;
  { std::ofstream o("src.txt"); o << "0123456789"; }
  bool r = fs::copy_file("src.txt", "dst.txt", ec);
  std::printf("copy=%d ec=%d size=%llu\n", (int)r, ec.value(), (unsigned long long)fs::file_size("dst.txt"));
  // existing, none -> false/error (throwing overload throws filesystem_error)
  bool threw = false;
  try { (void)fs::copy_file("src.txt", "dst.txt"); } catch (const fs::filesystem_error& e) { threw = e.code().value() != 0; }
  std::printf("threw=%d\n", (int)threw);
  // skip_existing returns false, no error
  std::error_code e2;
  bool r2 = fs::copy_file("src.txt", "dst.txt", fs::copy_options::skip_existing, e2);
  std::printf("skip=%d ec=%d\n", (int)r2, e2.value());
  // overwrite_existing replaces older
  { std::ofstream o("dst.txt"); o << "OLD"; }
  std::error_code e3;
  bool r3 = fs::copy_file("src.txt", "dst.txt", fs::copy_options::overwrite_existing, e3);
  std::printf("ow=%d ec=%d size=%llu\n", (int)r3, e3.value(), (unsigned long long)fs::file_size("dst.txt"));
  // update_existing: dest newer than src -> false
  auto future = fs::last_write_time("dst.txt") + std::chrono::hours(24);
  fs::last_write_time("dst.txt", future, ec);
  std::error_code e4;
  bool r4 = fs::copy_file("src.txt", "dst.txt", fs::copy_options::update_existing, e4);
  std::printf("upd_newer=%d ec=%d\n", (int)r4, e4.value());
  // update_existing: dest older -> true
  auto past = fs::last_write_time("dst.txt") - std::chrono::hours(48 - 100);
  fs::last_write_time("dst.txt", past, ec);
  std::error_code e5;
  bool r5 = fs::copy_file("src.txt", "dst.txt", fs::copy_options::update_existing, e5);
  std::printf("upd_older=%d ec=%d\n", (int)r5, e5.value());
  // missing source
  std::error_code e6;
  bool r6 = fs::copy_file("nosuch_src_xyz", "d2.txt", e6);
  std::printf("missing=%d ec=%d\n", (int)r6, (int)(e6.value() != 0));
  // copying a directory -> error
  fs::create_directory("ddir", ec);
  std::error_code e7;
  bool r7 = fs::copy_file("ddir", "d3", e7);
  std::printf("dir=%d ec=%d\n", (int)r7, (int)(e7.value() != 0));
  return 0;
}
