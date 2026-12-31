#include <fstream>
#include <cstdio>
int main(){
  std::fstream a("sw2.txt", std::ios::out), b;
  a.swap(b); b.swap(a);
  std::printf("a_open=%d b_open=%d\n", (int)a.is_open(), (int)b.is_open());
  a.close(); std::remove("sw2.txt");
}
