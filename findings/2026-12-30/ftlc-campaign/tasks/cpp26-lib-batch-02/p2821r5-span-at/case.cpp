#include <span>
#include <cstdio>
#include <stdexcept>
int main(){
  int a[4] = {10, 20, 30, 40};
  std::span<int> s(a);
  printf("%d %d\n", s.at(0), s.at(3));
  try { (void)s.at(4); printf("no-throw\n"); } catch (const std::out_of_range&) { printf("threw\n"); }
  std::span<int, 0> empty;
  try { (void)empty.at(0); printf("empty-no-throw\n"); } catch (const std::out_of_range&) { printf("empty-threw\n"); }
}
