#include <fstream>
#include <cstdio>
int main(){
  std::ofstream a("fa_tmp.txt"); a << "z"; a.flush();
  std::ofstream b;
  b = std::move(a);
  std::printf("b_open=%d a_open=%d\n", (int)b.is_open(), (int)a.is_open());
  b.close(); std::remove("fa_tmp.txt");
}
