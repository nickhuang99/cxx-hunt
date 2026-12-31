#include <string>
#include <utility>
#include <cstdio>
int main(){
  std::string a = "ab", b = "cd";
  swap(a, b);
  std::printf("%s %s\n", a.c_str(), b.c_str());
}
