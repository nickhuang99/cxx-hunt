#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){
  fs::file_status a{fs::file_type::regular}, b{fs::file_type::regular}, c{fs::file_type::directory};
  std::printf("%d %d\n", a == b ? 1 : 0, a == c ? 1 : 0);
  return 0;
}
