#include <fstream>
#include <cstdio>
int main(){
  { std::ofstream o("ia_tmp.txt"); o << "k"; }
  std::ifstream a("ia_tmp.txt"), b;
  b = std::move(a);
  char c = 0; b.get(c);
  b.close(); std::remove("ia_tmp.txt");
  std::printf("c=%c b_open_after=%d\n", c, (int)b.is_open());
}
