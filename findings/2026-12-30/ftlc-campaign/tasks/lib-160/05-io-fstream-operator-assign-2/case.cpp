#include <fstream>
#include <cstdio>
int main(){
  { std::ofstream o("fb2.txt", std::ios::app); o << ""; }
  std::ifstream a("fb2.txt");
  std::ifstream b;
  b = std::move(a);
  std::printf("b_is_open=%d\n", (int)b.is_open());
  b.close(); std::remove("fb2.txt");
}
