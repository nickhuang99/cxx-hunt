// P0414R2 shared_ptr/weak_ptr array support (operator[] subscript on managed arrays)
#include <memory>
#include <cstdio>
int main(){
  std::shared_ptr<int[]> p(new int[4]{10,20,30,40});
  p[2] = 99;
  std::printf("arr %d %d %d\n", p[0], p[2], p[3]);
  std::weak_ptr<int[]> w = p;
  auto q = w.lock();
  std::printf("weak %d %d\n", q[1], (int)q.use_count());
  std::shared_ptr<int[3]> b(new int[3]{1,2,3});
  b[1] = 7;
  std::printf("bound %d %d\n", b[0], b[1]);
  p.reset(new int[2]{5,6});
  std::printf("reset %d\n", p[1]);
  return 0;
}
