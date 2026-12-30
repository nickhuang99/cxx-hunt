#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::stringbuf a; a.sputn("abc",3); a.pubseekoff(0,std::ios_base::beg);
  std::allocator<char> al = a.get_allocator();
  std::stringbuf b(std::move(a), al);
  std::string s = std::move(b).str();
  printf("%zu %s\n", s.size(), s.c_str()); }
