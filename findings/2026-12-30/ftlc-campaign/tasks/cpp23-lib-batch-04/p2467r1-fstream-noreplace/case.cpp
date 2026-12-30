#include <fstream>
#include <cstdio>
#include <string>
// P2467R1: std::ios::noreplace — open for output fails if the file already exists
int main(){
  std::string p = "/tmp/ftlc-lib04-noreplace.txt";
  std::remove(p.c_str());
  std::ofstream a; a.open(p, std::ios::out); std::printf("%d ", (int)a.is_open()); a.close();
  std::ofstream b; b.open(p, std::ios::out | std::ios::noreplace); std::printf("%d ", (int)b.is_open());
  std::remove(p.c_str());
  std::ofstream c; c.open(p, std::ios::out | std::ios::noreplace); std::printf("%d ", (int)c.is_open());
  std::ofstream d; d.open(p, std::ios::out | std::ios::noreplace | std::ios::trunc); std::printf("%d ", (int)d.is_open());
  std::printf("%d\n", (int)(bool)(std::ios::noreplace));
  std::remove(p.c_str());
}
