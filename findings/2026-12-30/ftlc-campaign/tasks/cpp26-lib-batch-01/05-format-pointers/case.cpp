#include <format>
#include <cstdio>
int main(){
  int x = 0;
  auto s = std::format("{:p}", static_cast<const void*>(&x));
  std::printf("p_len=%d x_prefix=%d\n", (int)s.size(), (int)(s.size()>2 && s[0]=='0' && (s[1]=='x'||s[1]=='X')));
  auto s2 = std::format("{:p}", static_cast<const void*>(nullptr));
  std::printf("null=%s\n", s2.c_str());
  auto s3 = std::format("{}", static_cast<const void*>(&x));
  std::printf("default_prefix=%d\n", (int)(s3.size()>2 && s3[0]=='0'));
  auto s4 = std::format("{:20}", static_cast<const void*>(&x));
  std::printf("width_len=%d\n", (int)s4.size());
  auto s5 = std::format("{:P}", static_cast<const void*>(&x));
  std::printf("upper_prefix=%d\n", (int)(s5[0]=='0' && s5[1]=='X'));
}
