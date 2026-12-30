// 11-copy-options — std::filesystem::copy_options enum + BitmaskType ops + copy_file use
#include <filesystem>
#include <fstream>
#include <cstdio>
#include <string>
namespace fs = std::filesystem;
int main(){
  std::error_code ec;
  { std::ofstream o("src.txt"); o << "hello-world"; }
  // copy_file: none on missing target copies
  fs::copy_file("src.txt", "a.txt", fs::copy_options::none, ec);
  std::printf("a=%d ec=%d\n", (int)fs::exists("a.txt"), ec.value());
  // none on existing target -> error
  fs::copy_file("src.txt", "a.txt", fs::copy_options::none, ec);
  std::printf("exists_ec=%d %d\n", (int)(ec.value() != 0), ec.value());
  ec.clear();
  // skip_existing -> true, no error, content unchanged
  { std::ofstream o("a.txt"); o << "OLD"; }
  bool r = fs::copy_file("src.txt", "a.txt", fs::copy_options::skip_existing, ec);
  std::printf("skip=%d-%d-%d\n", (int)r, ec.value(), (int)fs::file_size("a.txt"));
  // overwrite_existing -> size now 11
  r = fs::copy_file("src.txt", "a.txt", fs::copy_options::overwrite_existing, ec);
  std::printf("ow=%d-%d-%llu\n", (int)r, ec.value(), (unsigned long long)fs::file_size("a.txt"));
  // update_existing on newer target -> false, no error
  { std::ofstream o("a.txt"); o << "NEWER-LONGER-CONTENT"; }
  r = fs::copy_file("src.txt", "a.txt", fs::copy_options::update_existing, ec);
  std::printf("upd=%d-%d\n", (int)r, ec.value());
  // BitmaskType operators
  fs::copy_options c = fs::copy_options::recursive | fs::copy_options::copy_symlinks;
  fs::copy_options d = c & fs::copy_options::recursive;
  fs::copy_options e = c ^ fs::copy_options::recursive;
  c |= fs::copy_options::skip_symlinks; c &= ~fs::copy_options::copy_symlinks;
  std::printf("bm=%d-%d-%d\n", (int)(d == fs::copy_options::recursive), (int)(e == fs::copy_options::copy_symlinks),
              (int)(c == (fs::copy_options::recursive | fs::copy_options::skip_symlinks)));
  std::printf("none=%d\n", (int)(fs::copy_options::none == static_cast<fs::copy_options>(0)));
  // copy() with directories_only
  fs::create_directories("tree/sub", ec);
  { std::ofstream o("tree/f.txt"); o << "data"; }
  fs::copy("tree", "tree3", fs::copy_options::recursive | fs::copy_options::directories_only, ec);
  std::printf("dirs_only=%d-%d-%d\n", ec.value(), (int)fs::is_directory("tree3/sub"), (int)fs::exists("tree3/f.txt"));
  return 0;
}
