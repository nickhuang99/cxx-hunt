#include <string>
#include <vector>
int main(){
  std::string s = "ab";
  std::vector<char> v{'c'};
  s.replace_with_range(0, 1, v);  // must be iterator pair
  return 0;
}
