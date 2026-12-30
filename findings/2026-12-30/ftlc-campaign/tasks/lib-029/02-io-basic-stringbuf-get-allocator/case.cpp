#include <sstream>
#include <cstdio>
int main(){ std::basic_stringbuf<char> sb{"hi"}; auto a = sb.get_allocator(); sb.str("longer");
  std::printf("s=%s same=%d\n", sb.str().c_str(), (int)(a == std::allocator<char>{})); }
