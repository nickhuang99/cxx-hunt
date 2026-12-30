// probe (20-create-directory_create_directories): empty path p == "" corner.
// ISO [fs.op.create.directories]: "Effects: Calls create_directory for each element of p that does not exist."
// The standard does not say what happens for an empty path (no elements) — gcc 16.2.0 / clang 23.1.7 (libstdc++-11)
// set ec=EINVAL(22) and return false; ftlc returns false with ec cleared. Recorded; ISO-silent corner.
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){
  std::error_code ec;
  bool r = fs::create_directories("", ec);
  std::printf("empty_directories=%d ec=%d\n", (int)r, ec.value());
  std::error_code e2;
  bool r2 = fs::create_directory("", e2);
  std::printf("empty_directory=%d ec_nonzero=%d\n", (int)r2, (int)(e2.value() != 0));
  return 0;
}
