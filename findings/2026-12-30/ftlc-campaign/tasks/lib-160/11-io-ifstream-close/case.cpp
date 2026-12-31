#include <fstream>
#include <cstdio>
int main(){
  { std::ofstream o("ic_tmp.txt"); o << "q"; }
  std::ifstream i("ic_tmp.txt");
  i.close();
  std::printf("is_open=%d\n", (int)i.is_open());
  std::remove("ic_tmp.txt");
}
