#include <valarray>
#include <utility>
#include <cstdio>
int main(){
  std::valarray<int> a{1,2}, b{3,4,5};
  std::swap(a, b);
  std::printf("%zu %d\n", a.size(), a[2]);
}
