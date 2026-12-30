#include <string>
#include <string_view>
#include <cstdio>
int main(){
  std::string s = "abcabc";
  // boundary / empty / longer-than-string probes
  std::printf("%d%d%d%d ", (int)s.contains('a'), (int)s.contains('c'), (int)s.contains('z'),
              (int)s.contains(std::string_view("")));
  std::printf("%d%d%d ", (int)s.contains("abcabc"), (int)s.contains("abcabca"), (int)s.contains("cabc"));
  std::string withnul("a\0b", 3);
  std::printf("%d%d\n", (int)withnul.contains(std::string_view("a\0b", 3)), (int)withnul.contains("b"));
}
