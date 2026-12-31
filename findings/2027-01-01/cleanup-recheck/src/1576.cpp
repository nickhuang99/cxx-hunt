#include <iterator>
int main(){
  using CI = std::common_iterator<int*, int*>;
  (void)sizeof(CI*);
  return 0;
}
