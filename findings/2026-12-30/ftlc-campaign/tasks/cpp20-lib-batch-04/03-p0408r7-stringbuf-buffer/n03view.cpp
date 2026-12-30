#include <sstream>
#include <string_view>
#include <cstdio>
int main(){ std::stringbuf a; a.str("abc"); a.pubseekoff(2,std::ios_base::beg,std::ios_base::out); a.sputc('X');
  std::string_view v=a.view(); printf("%zu %s\n", v.size(), std::string(v).c_str()); }
