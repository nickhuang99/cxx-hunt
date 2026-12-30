#include <sstream>
#include <string_view>
#include <cstdio>
int main(){ std::stringstream ss; ss << "abcd"; const auto& cs = ss;
  std::string_view a = cs.view();
  ss << "efghijklmnop"; std::string_view b = ss.view();
  std::printf("a=%zu b=%zu\n", a.size(), b.size()); }
