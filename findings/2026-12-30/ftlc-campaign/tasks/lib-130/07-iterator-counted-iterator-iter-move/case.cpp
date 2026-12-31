#include <iterator>
#include <vector>
#include <string>
#include <cstdio>
int main(){
  std::vector<std::string> v{"hi"};
  std::counted_iterator it{v.begin(), 1};
  std::string s = std::ranges::iter_move(it);
  std::printf("%s %zu\n", s.c_str(), v[0].size());
  return 0;
}
