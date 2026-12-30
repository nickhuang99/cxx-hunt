#include <unordered_set>
#include <vector>
#include <cstdio>
int main(){
  std::unordered_multiset<int> s{1,1};
  std::vector<int> v{1,2,2,3};
  s.insert_range(v);
  std::printf("sz=%zu n1=%zu n2=%zu n3=%zu\n", s.size(), s.count(1), s.count(2), s.count(3));
}
