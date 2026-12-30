// 16-relative-proximate — std::filesystem::relative / proximate
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){
  std::error_code ec;
  fs::create_directories("a/b", ec);
  auto cwd = fs::current_path(ec);
  auto r = fs::relative("a/b", "a", ec);
  std::printf("rel=%s ec=%d\n", r.generic_string().c_str(), ec.value());
  auto r2 = fs::relative("a/b", "a/b", ec);
  std::printf("same=%s ec=%d\n", r2.generic_string().c_str(), ec.value());
  auto r3 = fs::relative("a", "a/b", ec);
  std::printf("up=%s ec=%d\n", r3.generic_string().c_str(), ec.value());
  // relative with explicit base
  auto r4 = fs::relative("/x/y/z", "/x", ec);
  std::printf("abs_base=%s ec=%d\n", r4.generic_string().c_str(), ec.value());
  // proximate differs when no common base: returns unchanged lexical path
  auto p = fs::proximate("/tmp/q/r", "/home/s", ec);
  std::printf("prox=%s ec=%d\n", p.generic_string().c_str(), ec.value());
  // proximate is relative when a common relative prefix exists
  auto p2 = fs::proximate("a/b", "a", ec);
  std::printf("prox2=%s ec=%d\n", p2.generic_string().c_str(), ec.value());
  // relative of nonexistent paths (lexical-only? actually requires both exist for canonical base)
  std::error_code e2;
  fs::create_directories("a/b/c", ec);
  auto r5 = fs::relative("a/b/c", "a", e2);
  std::printf("rel_real=%s ec=%d\n", r5.generic_string().c_str(), e2.value());
  // relative with '.' base
  auto r6 = fs::relative(cwd / "a", cwd, ec);
  std::printf("dotbase=%s ec=%d\n", r6.generic_string().c_str(), ec.value());
  return 0;
}
