// 12-directory-options — std::filesystem::directory_options enum + iterator behavior
#include <filesystem>
#include <fstream>
#include <cstdio>
#include <string>
#include <vector>
#include <algorithm>
namespace fs = std::filesystem;
int main(){
  std::error_code ec;
  fs::create_directories("real/sub", ec);
  { std::ofstream o("real/inner.txt"); o << "i"; }
  fs::create_symlink("real", "linkdir", ec);
  // default: symlink not followed -> "linkdir" is an entry but not traversed
  auto names_of = [](fs::directory_iterator it) -> std::vector<std::string> {
    std::vector<std::string> v;
    for (auto& e : it) v.push_back(e.path().filename().string());
    std::sort(v.begin(), v.end());
    return v;
  };
  std::vector<std::string> a;
  for (auto& e : fs::directory_iterator(".")) a.push_back(e.path().filename().string());
  std::sort(a.begin(), a.end());
  std::string s; for (auto& x : a) { s += x; s += ","; }
  std::printf("dot=%s\n", s.c_str());
  // recursive over a dir containing a symlink-to-dir: default no follow
  int n_default = 0, n_follow = 0;
  for (auto& e : fs::recursive_directory_iterator(".")) { (void)e; ++n_default; }
  for (auto& e : fs::recursive_directory_iterator(".", fs::directory_options::follow_directory_symlink)) { (void)e; ++n_follow; }
  std::printf("follow_bigger=%d\n", (int)(n_follow > n_default));
  // options bitmask
  fs::directory_options opt = fs::directory_options::follow_directory_symlink | fs::directory_options::skip_permission_denied;
  std::printf("bm=%d %d\n", (int)((opt & fs::directory_options::follow_directory_symlink) != fs::directory_options::none),
              (int)((opt & fs::directory_options::skip_permission_denied) != fs::directory_options::none));
  // constructor taking options
  fs::directory_iterator di(".", fs::directory_options::none, ec);
  std::printf("ctor_opt=%d\n", (int)(ec.value() == 0));
  return 0;
}
