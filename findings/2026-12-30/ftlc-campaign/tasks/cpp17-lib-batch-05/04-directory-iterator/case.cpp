// 04-directory-iterator — std::filesystem::directory_iterator
#include <filesystem>
#include <fstream>
#include <cstdio>
#include <algorithm>
#include <vector>
#include <string>
namespace fs = std::filesystem;
int main(){
  std::error_code ec;
  fs::create_directories("it/sub", ec);
  for (const char* n : {"a.txt","b.txt","c.log"}) { std::ofstream o(std::string("it/") + n); o << "x"; }
  // default ctor == end
  fs::directory_iterator end;
  std::vector<std::string> names;
  fs::directory_iterator it("it");
  while (it != end) { names.push_back(it->path().filename().string()); ++it; }
  std::sort(names.begin(), names.end());
  for (auto& n : names) std::printf("%s\n", n.c_str());
  // increment with ec overload and range-for
  int cnt = 0;
  for (auto& e : fs::directory_iterator("it")) { (void)e; ++cnt; }
  std::printf("cnt=%d\n", cnt);
  fs::directory_iterator it2("it/sub", ec);
  std::printf("empty_dir at_end=%d ec=%d\n", (int)(it2 == end), ec.value());
  // missing directory: error
  fs::directory_iterator bad("no_such_dir_xyz", ec);
  std::printf("bad ec=%d at_end=%d\n", (int)(ec.value() != 0), (int)(bad == end));
  ec.clear();
  // increment past end throws / default-constructed iterator copy
  fs::directory_iterator it3("it");
  auto it4 = it3;
  std::printf("copy_equal=%d\n", (int)(it3 == it4));
  // non-recursive: sub counted once
  std::printf("has_sub=%d\n", (int)(std::find(names.begin(), names.end(), "sub") != names.end()));
  return 0;
}
