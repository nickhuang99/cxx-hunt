#include <string>
#include <cstdio>
int main(){ std::string s = "abc"; s += "de";
  printf("%zu %s\n", s.size(), s.c_str()); }
