#include <fstream>
#include <cstdio>
int main(){
  { std::ofstream o("fs_tmp.txt"); o << "ab"; }
  std::fstream f("fs_tmp.txt", std::ios::in);
  char b[4] = {}; f.read(b, 2);
  std::remove("fs_tmp.txt");
  std::printf("%s open=%d\n", b, (int)f.is_open());
}
