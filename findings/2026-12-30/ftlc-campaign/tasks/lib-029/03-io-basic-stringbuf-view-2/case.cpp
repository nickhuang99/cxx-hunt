#include <sstream>
#include <cstdio>
int main(){ std::basic_stringbuf<char> sb; sb.str("abc");
  auto n1 = sb.view().size(); sb.str("hello world"); auto n2 = sb.view().size();
  std::printf("n1=%zu n2=%zu\n", n1, n2); }
