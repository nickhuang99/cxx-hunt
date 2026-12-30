#include <fstream>
#include <cstdio>
int main(){
  { std::ofstream o("min_h.txt"); o << "x"; }
  std::ifstream f("min_h.txt");
  auto h = f.native_handle();
  std::printf("ok=%d\n", (int)(h >= 0));
}
