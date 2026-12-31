#include <string>
#include <cstdio>
int main(){
  std::string s = "foobar";
  std::printf("%d %d\n", (int)s.starts_with("foo"), (int)s.starts_with("bar"));
}
