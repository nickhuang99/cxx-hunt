// standard library/cpo — page 'standard library/cpo' describes C++20 customization-point objects;
// the mirror has no such page (standard_library/cpo.html missing). Under C++11 the closest
// standardized non-member utility is std::begin/std::end/std::swap from <iterator>/<utility>.
#include <iterator>
#include <utility>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  int a=1,b=2; std::swap(a,b);
  std::printf("begin=%d sum=%d swap=%d,%d\n", *std::begin(v), std::begin(v)[0]+std::begin(v)[2], a, b);
  return 0;
}
