#include <string>
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::string s = "abcd";
  std::vector<char> v{'1','2'};
  auto it = s.insert_range(s.cbegin()+2, v);
  std::printf("%s|%c ", s.c_str(), *it);
  auto gen = std::views::iota('p','t');
  it = s.insert_range(s.begin(), gen);
  std::printf("%s|%c|%d ", s.c_str(), *it, (int)(it == s.begin()));
  std::vector<char> e;
  it = s.insert_range(s.end()-1, e);
  std::printf("%s|%d\n", s.c_str(), (int)(*it == 'd'));
}
