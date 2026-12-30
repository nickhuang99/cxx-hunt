#include <algorithm>
int main(){
  // 4 ints without a comparator: clamp has no such overload
  auto x = std::clamp(1, 2, 3, 4);
  (void)x;
}
