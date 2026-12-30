#include <sstream>
#include <cstdio>
int main(){ std::basic_stringbuf<char> sb{"abc"}; auto a = sb.get_allocator();
  std::string s = sb.str();
  std::printf("s=%s same=%d len=%zu\n", s.c_str(), (int)(a == std::allocator<char>{}), sb.str().size()); }
