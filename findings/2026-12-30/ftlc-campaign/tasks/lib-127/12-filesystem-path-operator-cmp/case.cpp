#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){
  fs::path a{"a/b"}, b{"a/b"}, c{"a/c"};
  std::printf("%d %d %d\n", a == b ? 1 : 0, a == c ? 1 : 0, a < c ? 1 : 0);
  return 0;
}
