// P2937R0: std::strtok is no longer a freestanding facility (removed from <cstring> freestanding)
#include <cstring>
#include <cstdio>
int main(){
  char b[] = "a,b,c";
  char* t = std::strtok(b, ",");
  int n = 0;
  while (t) { ++n; t = std::strtok(nullptr, ","); }
  printf("%d\n", n);
}
