#include <filesystem>
#include <cstdio>
int main(){
  std::filesystem::directory_entry a{"x"}, b{std::filesystem::path{"x"}}, c{"y"};
  std::printf("%d %d\n", a == b ? 1 : 0, a == c ? 1 : 0);
  return 0;
}
