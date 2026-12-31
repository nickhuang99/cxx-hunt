#include <fstream>
#include <cstdio>
int main(){
  { std::ofstream o("is2_tmp.txt"); o << "w"; }
  std::ifstream a("is2_tmp.txt"), b;
  a.swap(b); b.swap(a);
  std::printf("a_open=%d b_open=%d\n", (int)a.is_open(), (int)b.is_open());
  a.close(); std::remove("is2_tmp.txt");
}
