#include <filesystem>
#include <system_error>
#include <cstdio>
namespace fs = std::filesystem;
int main(){
  fs::directory_entry e{fs::path{"/nonexistent-ftlc-path"}};
  std::error_code ec;
  auto st = e.status(ec);
  std::printf("%d %d\n", st.type() == fs::file_type::not_found ? 1 : 0, ec ? 1 : 0);
  return 0;
}
