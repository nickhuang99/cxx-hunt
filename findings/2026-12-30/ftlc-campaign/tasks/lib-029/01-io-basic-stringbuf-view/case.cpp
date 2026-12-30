#include <sstream>
#include <string_view>
#include <cstdio>
int main(){ std::basic_stringbuf<char> sb{"abcde"};
  std::string_view v = sb.view();
  std::printf("size=%zu first=%c\n", v.size(), v.empty() ? '?' : v[0]); }
