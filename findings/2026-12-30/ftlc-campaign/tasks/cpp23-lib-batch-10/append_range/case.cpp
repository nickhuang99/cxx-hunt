#include <string>
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::string s = "x";
  auto gen = std::views::iota('0','4');
  s.append_range(gen);
  std::printf("%s ", s.c_str());
  std::string other = "yz";
  s.append_range(other);
  std::printf("%s ", s.c_str());
  // subrange over another string: valid container-compatible-range
  s.append_range(std::ranges::subrange(other.begin(), other.begin()+1));
  std::printf("%s ", s.c_str());
  s.append_range(std::views::empty<char>);
  std::printf("%s|%zu\n", s.c_str(), s.size());
}
