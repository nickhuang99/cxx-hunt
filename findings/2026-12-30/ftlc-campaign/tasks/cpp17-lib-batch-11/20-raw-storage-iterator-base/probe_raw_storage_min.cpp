#include <memory>
int main(){
  int buf[1];
  std::raw_storage_iterator<int*, int> it(buf);
  *it = 5;
  return it.base() == buf ? 0 : 1;
}
