// 15-canonical-weakly-canonical — std::filesystem::canonical / weakly_canonical
#include <filesystem>
#include <fstream>
#include <cstdio>
namespace fs = std::filesystem;
int main(){
  std::error_code ec;
  fs::create_directories("d/sub", ec);
  { std::ofstream o("d/f.txt"); o << "x"; }
  fs::create_symlink("f.txt", "d/link", ec);
  auto cwd = fs::current_path(ec);
  auto c = fs::canonical("d/sub/../link", ec);
  std::printf("canon ec=%d abs=%d tail=%s\n", ec.value(), (int)c.is_absolute(), c.filename().string().c_str());
  std::printf("canon_resolved=%d\n", (int)(c == (cwd / "d" / "f.txt").lexically_normal()));
  // canonical on missing path -> error
  std::error_code e2;
  auto bad = fs::canonical("d/nope/q.txt", e2);
  std::printf("canon_missing_ec=%d empty=%d\n", (int)(e2.value() != 0), (int)bad.empty());
  // canonical on empty path -> error (POSIX: ENOENT)
  std::error_code e3;
  auto ce = fs::canonical("", e3);
  std::printf("canon_empty_ec=%d empty=%d\n", (int)(e3.value() != 0), (int)ce.empty());
  // weakly_canonical: existing prefix canonical, nonexisting tail appended lexically
  auto w = fs::weakly_canonical("d/sub/../nope/q.txt", ec);
  std::printf("weak ec=%d abs=%d tail=%s\n", ec.value(), (int)w.is_absolute(), w.filename().string().c_str());
  std::printf("weak_prefix=%d\n", (int)(w.string().rfind((cwd / "d").string(), 0) == 0));
  // weakly_canonical of existing file == canonical
  auto w2 = fs::weakly_canonical("d/link", ec);
  std::printf("weak_exist=%d ec=%d\n", (int)(w2 == c), ec.value());
  // weakly_canonical of empty path returns empty
  auto w3 = fs::weakly_canonical("", ec);
  std::printf("weak_empty=%d ec=%d\n", (int)w3.empty(), ec.value());
  return 0;
}
