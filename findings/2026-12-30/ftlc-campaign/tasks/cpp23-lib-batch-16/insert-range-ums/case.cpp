#include <unordered_set>
#include <vector>
#include <string>
#include <cstdio>
int main(){
  std::unordered_multiset<std::string> ms;
  ms.insert_range(std::vector<std::string>{"a","bb","a"});
  ms.insert_range(std::vector<std::string>{});
  std::unordered_multiset<std::string> other{"bb","c"};
  ms.insert_range(other);
  std::printf("sz=%zu a=%zu bb=%zu c=%zu\n", ms.size(), ms.count("a"), ms.count("bb"), ms.count("c"));
}
