#include <fstream>
#include <cstdio>
int main(){
  { std::ofstream o("is_tmp.txt"); o << "v"; }
  std::ifstream a("is_tmp.txt"), b;
  a.swap(b);
  std::printf("a_open=%d b_open=%d\n", (int)a.is_open(), (int)b.is_open());
  b.close(); std::remove("is_tmp.txt");
}
