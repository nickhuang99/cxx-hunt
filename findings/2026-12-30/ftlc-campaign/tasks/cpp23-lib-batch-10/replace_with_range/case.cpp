#include <string>
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::string s = "0123456789";
  std::string src = "ABCDE";
  // subrange: valid container-compatible-range
  s.replace_with_range(s.begin()+2, s.begin()+6, std::ranges::subrange(src.begin()+1, src.begin()+3));
  std::printf("%s ", s.c_str());
  auto gen = std::views::iota('a','d');
  s.replace_with_range(s.begin(), s.begin()+2, gen);
  std::printf("%s ", s.c_str());
  std::vector<char> empty;
  s.replace_with_range(s.begin()+1, s.end()-1, empty);
  std::printf("%s|%zu\n", s.c_str(), s.size());
}
