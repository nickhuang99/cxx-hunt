#include <string>
#include <vector>
#include <cstdio>
int main(){
  std::string s = "hello world";
  std::vector<char> v{'_'};
  std::string& r = s.replace_with_range(s.begin()+5, s.begin()+11, v);
  std::printf("%s|%d ", s.c_str(), (int)(&r == &s));
  std::vector<char> empty;
  s.replace_with_range(s.begin(), s.begin()+1, empty);
  std::printf("%s|%zu ", s.c_str(), s.size());
  std::vector<char> tail{'!'};
  s.replace_with_range(s.end(), s.end(), tail);
  std::printf("%s\n", s.c_str());
}
