#include <algorithm>
#include <vector>
struct NC{int v; NC(int x):v(x){} NC(const NC&)=delete; NC& operator=(const NC&)=delete; NC& operator=(NC&&)=delete;};
int main(){std::vector<NC> s; s.emplace_back(1); std::vector<NC> d; d.emplace_back(2);
  auto r=std::ranges::move(s.begin(), s.end(), d.begin()); return 0;}
