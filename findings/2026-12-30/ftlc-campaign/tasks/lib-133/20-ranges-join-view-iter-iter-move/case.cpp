#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main(){
  std::vector<std::string> v{"ab", "cd"};
  auto j = std::views::join(v);
  auto it = j.begin();
  std::string s;
  s.push_back(std::ranges::iter_move(it));
  std::printf("%c %c %c\n", *it, *std::ranges::next(it), s[0]);
}
