#include <string>
#include <vector>
#include <cstdio>
int main(){
  std::string s = "hello";
  std::vector<char> v{'X','Y'};
  auto it = s.insert_range(s.begin()+1, v);
  std::printf("%s|%zu|%c ", s.c_str(), s.size(), *it);
  std::vector<char> empty;
  auto it2 = s.insert_range(s.end(), empty);
  std::printf("%s|%d ", s.c_str(), (int)(it2 == s.end()));
  std::vector<char> tail{'!'};
  s.insert_range(s.end(), tail);
  std::printf("%s\n", s.c_str());
}
