#include <fstream>
#include <utility>
#include <cstdio>
int main(){
  std::fstream a("sw4.txt", std::ios::out), b("sw5.txt", std::ios::out);
  std::swap(a, b);
  std::printf("both_open=%d\n", (int)(a.is_open() && b.is_open()));
  a.close(); b.close(); std::remove("sw4.txt"); std::remove("sw5.txt");
}
