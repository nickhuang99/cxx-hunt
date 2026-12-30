// 07-space-info — std::filesystem::space_info + std::filesystem::space
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){
  fs::space_info si{100, 20, 10};
  std::printf("field=%llu %llu %llu\n", (unsigned long long)si.capacity, (unsigned long long)si.free, (unsigned long long)si.available);
  std::error_code ec;
  auto s = fs::space(".", ec);
  std::printf("ec=%d cap_pos=%d free_le_cap=%d avail_le_free=%d\n", ec.value(),
              (int)(s.capacity > 0), (int)(s.free <= s.capacity), (int)(s.available <= s.free));
  // aggregate initialization via designated-like copy
  fs::space_info copy = s;
  std::printf("copy=%d\n", (int)(copy.capacity == s.capacity && copy.free == s.free && copy.available == s.available));
  // error_space on non-existent path with and without error_code
  std::error_code e2;
  auto bad = fs::space("no_such_path_xyz/abc", e2);
  std::printf("bad ec=%d cap=%llu avail=%llu\n", (int)(e2.value() != 0), (unsigned long long)bad.capacity, (unsigned long long)bad.available);
  bool threw = false;
  try { (void)fs::space("no_such_path_xyz/abc"); } catch (const fs::filesystem_error&) { threw = true; }
  std::printf("threw=%d\n", (int)threw);
  return 0;
}
