#include <iterator>
#include <vector>
#include <list>
int main(){
  std::vector<int> v{1,2};
  std::list<int> l{1,2};
  auto a = std::make_move_iterator(v.begin());
  auto b = std::make_move_iterator(l.begin());
  // negative: move_iterator comparison requires the SAME underlying iterator type
  auto r = (a == b);
  return r;
}
