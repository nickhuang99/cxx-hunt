#include <inplace_vector>
#include <new>
#include <cstdio>
// P0843R14: std::inplace_vector — dynamically-resizable vector with fixed capacity
int main() {
  std::inplace_vector<int, 4> v{1, 2, 3};
  v.push_back(4);
  printf("%zu %d %d %zu\n", v.size(), v[1], v.back(), v.capacity());
  std::optional<int&> r = v.try_push_back(5);   // full: returns nullopt, not throw (P0843R14)
  printf("%d %d %zu\n", (int)r.has_value(), r.has_value() ? *r : -1, v.size());
  bool threw = false;
  try { v.push_back(6); } catch (const std::bad_alloc&) { threw = true; }
  printf("%d\n", (int)threw);
  v.erase(v.begin());
  printf("%zu %d %d\n", v.size(), v.front(), v.back());
  v.pop_back();
  printf("%zu %d\n", v.size(), v.back());
  return 0;
}
