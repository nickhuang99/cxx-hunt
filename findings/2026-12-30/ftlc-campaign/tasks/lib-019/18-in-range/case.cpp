#include <utility>
#include <cstdio>
#include <cstdint>
int main() {
  printf("%d %d %d %d %d\n",
    (int)std::in_range<std::size_t>(-1),
    (int)std::in_range<std::size_t>(42),
    (int)std::in_range<int>(std::int64_t(5)),
    (int)std::in_range<int>(std::int64_t(1) << 40),
    (int)std::in_range<unsigned char>(255));
  printf("%d %d %d\n",
    (int)std::in_range<int>(-1),
    (int)std::in_range<unsigned>(0),
    (int)std::in_range<short>(40000));
}
