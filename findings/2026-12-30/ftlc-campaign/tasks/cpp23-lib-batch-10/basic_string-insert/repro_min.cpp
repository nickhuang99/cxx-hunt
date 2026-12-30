#include <string>
#include <cstdio>
int main(){
  std::string s = "ab", t = "XY";
  s.insert(s.begin(), t);   // no such overload in C++23: insert(iterator, string)
  std::printf("%s\n", s.c_str());
}
