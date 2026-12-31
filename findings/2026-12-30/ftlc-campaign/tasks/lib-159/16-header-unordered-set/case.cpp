#include <unordered_set>
#include <cstdio>
int main(){
  std::unordered_set<int> s{1,2,2,3};
  s.insert(4);
  std::printf("%zu %zu\n", s.size(), s.count(2));
}
