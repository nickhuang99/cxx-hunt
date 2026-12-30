#include <string>
#include <string_view>
#include <cstdio>
int main(){
  std::string s = "abc";
  s.insert(1, "XY");                       // (1) pos, ptr
  std::printf("%s ", s.c_str());
  s.insert(0, 2, '#');                     // (2) pos, count, ch
  std::printf("%s ", s.c_str());
  s.insert(1, std::string_view("12345"), 1, 2); // (3) sv, pos2, count2
  std::printf("%s ", s.c_str());
  std::string t = "zzz";
  s.insert(s.size(), std::string_view(t)); // (5) sv-convertible at end
  std::printf("%s ", s.c_str());
  auto it = s.insert(s.begin(), 'S');      // insert(iterator, ch) returns iterator
  std::printf("%s|%c|%d ", s.c_str(), *it, (int)(it == s.begin()));
  auto it2 = s.insert(s.end(), 2, '.');    // insert(iterator, count, ch) returns iterator
  std::printf("%s|%d\n", s.c_str(), (int)(it2 == s.end()-2));
}
