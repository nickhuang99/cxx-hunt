#include <bitset>
#include <cstdio>
int main(){ std::bitset<8> b(0b1010); b.set(0);
  printf("%zu %d %s\n", b.count(), (int)b.test(1), b.to_string().c_str()); }
