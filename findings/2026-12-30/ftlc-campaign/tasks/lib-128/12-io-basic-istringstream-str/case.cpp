#include <sstream>
#include <string>
#include <cstdio>
int main(){
  std::istringstream is("10 20");
  is.str("30 40");
  int a = 0, b = 0; is >> a >> b;
  std::printf("%d %d %s\n", a, b, is.str().c_str());
  return 0;
}
