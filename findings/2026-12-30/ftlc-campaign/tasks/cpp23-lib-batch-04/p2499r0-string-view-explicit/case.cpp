#include <string_view>
#include <vector>
#include <cstdio>
// P2499R0: basic_string_view range constructor is explicit
int main(){
  std::vector<char> v{'a','b'};
  std::string_view sv{v.begin(), v.end()};
  std::string_view sv2{v};
  std::printf("%.*s %.*s\n", (int)sv.size(), sv.data(), (int)sv2.size(), sv2.data());
}
