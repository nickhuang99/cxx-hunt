// 17-copy — std::filesystem::copy
#include <filesystem>
#include <fstream>
#include <cstdio>
#include <string>
#include <vector>
#include <algorithm>
namespace fs = std::filesystem;
static std::string listing(const char* root){
  std::vector<std::string> v;
  for (auto& e : fs::recursive_directory_iterator(root)) v.push_back(e.path().lexically_relative(root).generic_string() + (e.is_directory() ? "/" : ""));
  std::sort(v.begin(), v.end());
  std::string s; for (auto& x : v) { s += x; s += ","; } return s;
}
int main(){
  std::error_code ec;
  fs::create_directories("src/sub", ec);
  { std::ofstream o("src/f.txt"); o << "data"; }
  { std::ofstream o("src/sub/g.txt"); o << "inner"; }
  // recursive copy to new dir
  fs::copy("src", "dst", fs::copy_options::recursive, ec);
  std::printf("rec ec=%d list=%s\n", ec.value(), listing("dst").c_str());
  std::printf("content=%llu\n", (unsigned long long)fs::file_size("dst/sub/g.txt"));
  // default (non-recursive) copy of dir: subdirectory skipped, file copied
  fs::copy("src", "dst2", fs::copy_options::none, ec);
  std::printf("flat ec=%d f=%d sub=%d\n", ec.value(), (int)fs::exists("dst2/f.txt"), (int)fs::exists("dst2/sub"));
  // copy_file to existing dest without overwrite -> error
  std::error_code e2;
  fs::copy("src/f.txt", "dst/f.txt", fs::copy_options::none, e2);
  std::printf("exists_ec=%d\n", (int)(e2.value() != 0));
  // skip_existing ok
  std::error_code e3;
  fs::copy("src/f.txt", "dst/f.txt", fs::copy_options::skip_existing, e3);
  std::printf("skip_ec=%d\n", e3.value());
  // overwrite_existing
  std::error_code e4;
  fs::copy("src/f.txt", "dst/f.txt", fs::copy_options::overwrite_existing, e4);
  std::printf("ow_ec=%d\n", e4.value());
  // copy symlink as symlink
  fs::create_symlink("f.txt", "src/lnk", ec);
  std::error_code e5;
  fs::copy("src/lnk", "dst/lnk", fs::copy_options::copy_symlinks, e5);
  std::printf("sym=%d ec=%d\n", (int)fs::is_symlink("dst/lnk"), e5.value());
  // copy into itself -> error
  std::error_code e6;
  fs::copy("dst", "dst/inner", fs::copy_options::recursive, e6);
  std::printf("self_ec=%d\n", (int)(e6.value() != 0));
  return 0;
}
