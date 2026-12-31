#include <iterator>
#include <vector>
#include <string>
#include <cstdio>
int main(){
  std::vector<std::string> v{"ab"};
  using CI = std::common_iterator<std::vector<std::string>::iterator, std::vector<std::string>::iterator>;
  CI ci{v.begin()};
  std::string s = std::ranges::iter_move(ci);
  std::printf("%s %zu\n", s.c_str(), v[0].size());
  return 0;
}
