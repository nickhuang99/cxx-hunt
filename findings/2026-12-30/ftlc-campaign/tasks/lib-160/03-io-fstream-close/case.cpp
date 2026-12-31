#include <fstream>
#include <cstdio>
int main(){
  std::ofstream o("fc_tmp.txt"); o << "x";
  o.close();
  int a = o.is_open();
  o.open("fc_tmp.txt");
  int b = o.is_open();
  o.close(); std::remove("fc_tmp.txt");
  std::printf("%d %d\n", a, b);
}
