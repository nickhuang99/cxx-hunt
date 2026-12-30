#include <functional>
int main(){
  // boyer_moore_searcher is not default-constructible
  std::boyer_moore_searcher<int> s;
  (void)s;
}
