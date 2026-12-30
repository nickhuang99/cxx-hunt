#include <numeric>
#include <vector>
#include <string>
#include <cstdio>
int main() {
  std::vector<std::string> v{"a", "b", "c"};
  std::string r = std::accumulate(v.begin(), v.end(), std::string());
  std::vector<int> iv{1, 2, 3, 4};
  int s = std::accumulate(iv.begin(), iv.end(), 0);
  printf("r=%s s=%d\n", r.c_str(), s);
  return 0;
}
