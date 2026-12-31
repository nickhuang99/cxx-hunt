#include <fstream>
#include <utility>
#include <cstdio>
int main(){
  std::fstream a("sw3.txt", std::ios::out), b;
  std::swap(a, b);
  std::printf("a_open=%d b_open=%d\n", (int)a.is_open(), (int)b.is_open());
  b.close(); std::remove("sw3.txt");
}
