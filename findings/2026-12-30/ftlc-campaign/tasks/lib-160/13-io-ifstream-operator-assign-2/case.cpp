#include <fstream>
#include <cstdio>
int main(){
  { std::ofstream o("ib_tmp.txt"); o << "1"; }
  std::ifstream a("ib_tmp.txt"), b("ib_tmp.txt");
  b = std::move(a);
  std::printf("b_open=%d\n", (int)b.is_open());
  b.close(); std::remove("ib_tmp.txt");
}
