#include <string>
#include <cstdio>
int main(){
  std::string a = "abc", b = "abd";
  std::printf("%d %d %d %d\n", (int)(a < b), (int)(a <= a), (int)(a == b), (int)(a != b));
}
