#include <memory>
#include <cstdio>
int main(){ std::unique_ptr<int> u(new int(2)); std::out_ptr_t<std::unique_ptr<int>> op(u);
  std::printf("%d\n", (int)(op.get()==u.get())); }
