#include <iterator>
#include <string>
#include <cstdio>
int main(){ std::string s = "hi";
  auto it = std::make_const_iterator(s.begin());
  printf("%c\n", it->at(0)); }
