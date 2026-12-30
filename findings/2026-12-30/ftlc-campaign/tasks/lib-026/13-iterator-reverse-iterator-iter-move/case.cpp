#include <iterator>
#include <string>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::string> v{"aa","bb","cc"};
  auto r = std::make_reverse_iterator(v.end());
  std::string s = std::ranges::iter_move(r);
  std::printf("moved=[%s] src=[%s]\n", s.c_str(), v.back().c_str()); }
