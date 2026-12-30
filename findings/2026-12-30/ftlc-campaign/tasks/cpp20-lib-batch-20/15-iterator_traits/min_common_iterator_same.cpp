// minimal repro 2: common_iterator<int*, int*> violates the class template constraint
// (!same_as<I,S> && copyable<I>, cppreference common_iterator; [iter.common.iterator])
#include <iterator>
int main(){
  using CI = std::common_iterator<int*, int*>;
  (void)sizeof(CI*);
  return 0;
}
