#include <string>
#include <cstdio>
int main(){
  std::string a = "abc", b = "abd";
  std::printf("%d %d %d\n", (int)a.compare(b) < 0, (int)a.compare(0, 2, b) < 0, a.compare("abc"));
}
