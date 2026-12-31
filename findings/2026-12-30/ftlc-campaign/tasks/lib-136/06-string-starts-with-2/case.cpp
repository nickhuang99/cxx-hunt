#include <string>
#include <cstdio>
int main(){
  std::string s = "foobar";
  std::printf("%d %d\n", (int)s.starts_with('f'), (int)s.starts_with('b'));
}
