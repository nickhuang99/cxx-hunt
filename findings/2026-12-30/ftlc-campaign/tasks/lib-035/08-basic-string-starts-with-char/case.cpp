#include <string>
#include <cstdio>
int main(){ std::string s = "";
  printf("%d %d %d\n", (int)s.starts_with('x'), (int)s.starts_with(""), (int)std::string("xy").starts_with("xyz")); }
