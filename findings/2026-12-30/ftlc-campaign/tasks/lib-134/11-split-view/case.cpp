#include <ranges>
#include <string>
#include <cstdio>
int main(){
  std::string s = "1,2,3";
  int n = 0, sum = 0;
  for (auto part : std::views::split(s, ',')) {
    ++n;
    for (char c : part) sum += c - '0';
  }
  std::printf("n=%d sum=%d\n", n, sum);
}
