#include <string>
#include <string_view>
#include <cstdio>
int main(){
  std::string s = "hello world";
  std::string_view sv = "hello world";
  std::printf("s_c=%d s_c0=%d sv_c=%d sv_empty=%d sv_null=%d\n",
    (int)s.contains("wor"), (int)s.contains("zzz"),
    (int)sv.contains('w'), (int)sv.contains(""), (int)sv.contains(std::string_view{}));
  std::printf("char_c=%d\n",(int)std::string("abc").contains('b'));
  return 0;
}
