// 05-recursive-directory-iterator — std::filesystem::recursive_directory_iterator
#include <filesystem>
#include <fstream>
#include <cstdio>
#include <algorithm>
#include <vector>
#include <string>
namespace fs = std::filesystem;
int main(){
  std::error_code ec;
  fs::create_directories("r/a/b", ec);
  { std::ofstream o("r/top.txt"); o << "1"; }
  { std::ofstream o("r/a/mid.txt"); o << "22"; }
  { std::ofstream o("r/a/b/deep.txt"); o << "333"; }
  std::vector<std::string> lines;
  for (auto it = fs::recursive_directory_iterator("r"); it != fs::recursive_directory_iterator(); ++it) {
    lines.push_back(it->path().lexically_relative("r").generic_string() + "@" + std::to_string(it.depth()) +
                    (it->is_directory() ? "D" : "F"));
  }
  std::sort(lines.begin(), lines.end());
  for (auto& l : lines) std::printf("%s\n", l.c_str());
  // depth and recursion_pending / disable_recursion_pending
  fs::recursive_directory_iterator it("r");
  int visited = 0;
  while (it != fs::recursive_directory_iterator()) {
    if (it->path().filename() == "a") { it.disable_recursion_pending(); std::printf("at_a depth=%d pending=%d\n", it.depth(), (int)it.recursion_pending()); }
    ++visited; ++it;
  }
  std::printf("visited=%d\n", visited);
  // pop
  fs::recursive_directory_iterator it2("r");
  ++it2;
  int d1 = it2.depth();
  it2.pop();
  std::printf("pop=%d->%d\n", d1, it2.depth());
  // missing dir with ec
  fs::recursive_directory_iterator bad("no_such_rdir", ec);
  std::printf("bad ec=%d\n", (int)(ec.value() != 0));
  return 0;
}
