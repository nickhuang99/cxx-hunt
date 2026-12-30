#include <span>
#include <array>
#include <vector>
#include <cstdio>
int main() {
  int arr[5] = {1, 2, 3, 4, 5};
  std::span<int> s(arr);
  std::span<int, 3> fixed(arr, 3);
  auto sub = s.subspan(1, 2);
  std::vector<int> v{7, 8};
  std::span<const int> cv(v);
  auto b = std::as_bytes(s);
  printf("size=%zu front=%d back=%d fixed=%zu sub=%zu sub0=%d cv=%zu cv1=%d bytes=%zu\n",
         s.size(), s.front(), s.back(), fixed.size(), sub.size(), sub[0],
         cv.size(), cv[1], b.size());
  return 0;
}
