#include <string>
#include <cstdio>
int main() {
  std::string s(100, 'a');
  auto c0 = s.capacity();
  s.reserve(10);            // P0966R1: reserve(smaller) must not shrink
  auto c1 = s.capacity();
  printf("keep=%d size=%zu\n", (int)(c1 >= c0), s.size());
  std::string t(200, 'b');
  t.reserve(500);
  printf("grow=%d\n", (int)(t.capacity() >= 500));
  return (c1 >= c0 && s.size() == 100) ? 0 : 1;
}
