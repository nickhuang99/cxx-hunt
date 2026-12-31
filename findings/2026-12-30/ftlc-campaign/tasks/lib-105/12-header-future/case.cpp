#include <future>
#include <cstdio>
int main(){ std::promise<int> p; auto f = p.get_future(); p.set_value(7);
  printf("%d\n", f.get()); }
