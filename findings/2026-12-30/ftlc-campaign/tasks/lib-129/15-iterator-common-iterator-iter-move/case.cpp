#include <iterator>
#include <string>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::string> v{"ab","cd"};
  using CI = std::common_iterator<std::counted_iterator<std::vector<std::string>::iterator>, std::default_sentinel_t>;
  CI it{std::counted_iterator{v.begin(), 2}};
  std::string s = std::ranges::iter_move(it);
  std::printf("moved=[%s]\n", s.c_str()); }
