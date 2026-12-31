#include <fstream>
#include <cstdio>
int main(){
  { std::ofstream o("if_tmp.txt"); o << "hello"; }
  std::ifstream i("if_tmp.txt");
  char b[8] = {}; i.read(b, 5);
  std::remove("if_tmp.txt");
  std::printf("%s open=%d\n", b, (int)i.is_open());
}
