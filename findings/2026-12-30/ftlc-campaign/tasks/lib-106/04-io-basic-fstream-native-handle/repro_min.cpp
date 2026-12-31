#include <fstream>
#include <type_traits>
#include <cstdio>
int main(){ using H = decltype(std::declval<std::filebuf>().native_handle());
  std::printf("%d\n", (int)std::is_same_v<H, int>); }
