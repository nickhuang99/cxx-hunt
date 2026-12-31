#include <string_view>
#include <cstdio>
int main(){
  std::string_view a = "abc", b = "abd", c = "ab";
  std::printf("%d %d %d %d\n", (int)(a.compare(b) < 0), (int)(a.compare(c) > 0), (int)a.compare(0, 2, "ab"),
              (int)a.compare(2, 1, "z"));
}
