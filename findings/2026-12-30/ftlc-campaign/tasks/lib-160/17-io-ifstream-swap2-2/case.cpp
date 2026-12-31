#include <fstream>
#include <utility>
#include <cstdio>
int main(){
  { std::ofstream o("is4_tmp.txt"); o << "t"; }
  std::ifstream a("is4_tmp.txt"), b("is4_tmp.txt");
  std::swap(a, b);
  std::printf("both_open=%d\n", (int)(a.is_open() && b.is_open()));
  a.close(); b.close(); std::remove("is4_tmp.txt");
}
