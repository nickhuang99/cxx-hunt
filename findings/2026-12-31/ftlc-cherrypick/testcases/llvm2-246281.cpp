#include <cstdio>
#include <new>

int main() {
  const int n = 1048577;  // one more than the default -fconstexpr-steps
  unsigned char * const p = new (std::nothrow) unsigned char[n];
  std::printf("%s\n", p ? "ok" : "NULL");
  delete[] p;
}
