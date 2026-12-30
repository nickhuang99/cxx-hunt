#include <syncstream>
#include <cstdio>
int main(){ std::basic_syncbuf<char> sb; auto a = sb.get_allocator();
  std::basic_syncbuf<char> s2{nullptr, std::allocator<char>{}};
  std::printf("same=%d wrapped=%d\n", (int)(a == s2.get_allocator()), s2.get_wrapped() == nullptr); }
