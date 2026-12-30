#include <algorithm>
#include <vector>
int main(){const std::vector<int> v{1,2,3};
  auto e=std::shift_left(v.begin(), v.end(), 1);
  auto f=std::shift_right(v.begin(), v.end(), 1); return (int)(e-v.begin())+(int)(f-v.begin());}
