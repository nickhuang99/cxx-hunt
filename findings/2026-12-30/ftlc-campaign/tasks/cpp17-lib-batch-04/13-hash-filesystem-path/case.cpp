// LWG3657 std::hash<std::filesystem::path>
#include <filesystem>
#include <functional>
#include <cstdio>
#include <unordered_set>
namespace fs = std::filesystem;
int main(){
  fs::path a = "/tmp/x/../y";
  fs::path b = a; // same lexical path
  fs::path c = "/tmp/x/y";
  std::hash<fs::path> h;
  std::printf("eq_hash=%d diff_lex=%d\n", (int)(h(a) == h(b)), (int)(h(a) == h(c)));
  std::printf("empty=%zu\n", h(fs::path{}));
  std::unordered_set<fs::path> s; s.insert(a); s.insert(b); s.insert(c);
  std::printf("set=%zu\n", s.size());
  return 0;
}
