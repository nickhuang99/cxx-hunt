// 14-absolute — std::filesystem::absolute
#include <filesystem>
#include <fstream>
#include <cstdio>
#include <string>
namespace fs = std::filesystem;
int main(){
  std::error_code ec;
  auto cwd = fs::current_path(ec);
  std::printf("cwd_abs=%d ec=%d\n", (int)cwd.is_absolute(), ec.value());
  auto a = fs::absolute("rel/file.txt", ec);
  std::printf("ec=%d abs=%d prefix_cwd=%d tail=%s\n", ec.value(), (int)a.is_absolute(),
              (int)(a.string().rfind(cwd.string(), 0) == 0), a.filename().string().c_str());
  // already absolute
  auto b = fs::absolute("/tmp/x/y", ec);
  std::printf("keep=%s ec=%d\n", b.string().c_str(), ec.value());
  // absolute does not normalize ".." (lexically only prefixes)
  auto c = fs::absolute("a/../b", ec);
  std::printf("keeps_dotdot=%d\n", (int)(c.string().find("..") != std::string::npos));
  std::string nrm = c.lexically_normal().string();
  std::string cs = cwd.string();
  std::string tail = nrm.rfind(cs, 0) == 0 ? ("<cwd>" + nrm.substr(cs.size())) : nrm;
  std::printf("normalized=%s\n", tail.c_str());
  // empty path -> cwd? Implementation: absolute("") -> current path (per [fs.op.absolute], returns current_path()/p)
  auto e = fs::absolute("", ec);
  std::printf("empty_eq_cwd=%d\n", (int)(e.lexically_normal() == cwd.lexically_normal()));
  // error overload: absolute on path with root_name only? On POSIX "/" is absolute.
  auto f = fs::absolute("/", ec);
  std::printf("root=%s ec=%d\n", f.string().c_str(), ec.value());
  // /.. is absolute and keeps ..
  auto g = fs::absolute("/..", ec);
  std::printf("rootdotdot=%s\n", g.string().c_str());
  return 0;
}
