// probe (DIFF 02-filesystem-error): C++17 [fs.class.filesystem.error] declares the copy constructor noexcept.
// Also check: ctor what_arg forms exist, and std::is_nothrow_copy_constructible.
#include <filesystem>
#include <type_traits>
#include <cstdio>
namespace fs = std::filesystem;
static_assert(std::is_nothrow_copy_constructible<fs::filesystem_error>::value,
              "filesystem_error copy ctor must be noexcept per [fs.class.filesystem.error]");
int main(){
  std::printf("nothrow_copy=%d\n", (int)std::is_nothrow_copy_constructible<fs::filesystem_error>::value);
  return 0;
}
