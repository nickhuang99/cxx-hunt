#include <fstream>
#include <utility>
#include <cstdio>
int main(){
  { std::ofstream o("is3_tmp.txt"); o << "u"; }
  std::ifstream a("is3_tmp.txt"), b;
  std::swap(a, b);
  std::printf("a_open=%d b_open=%d\n", (int)a.is_open(), (int)b.is_open());
  b.close(); std::remove("is3_tmp.txt");
}
