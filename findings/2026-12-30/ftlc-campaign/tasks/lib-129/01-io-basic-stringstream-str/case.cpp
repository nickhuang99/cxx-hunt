#include <sstream>
#include <string>
#include <cstdio>
int main(){
  std::stringstream ss;
  ss << 1 << 'x';
  std::string s = ss.str();
  ss.str("");
  int a = 0; ss >> a;
  std::printf("%s %d %d\n", s.c_str(), a, (int)ss.eof());
  return 0;
}
