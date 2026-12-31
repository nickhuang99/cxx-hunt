#include <fstream>
#include <cstdio>
int main(){
  std::fstream a("sw1.txt", std::ios::out), b;
  a.swap(b);
  std::printf("a_open=%d b_open=%d\n", (int)a.is_open(), (int)b.is_open());
  b.close(); std::remove("sw1.txt");
}
