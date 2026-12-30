#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>

// range without size() member, but with sized sentinel (pointer pair) -> size via end-begin
struct PtrRange { const int* b; const int* e; };
const int* begin(const PtrRange& r) { return r.b; }
const int* end(const PtrRange& r) { return r.e; }

// range with ADL size() only
struct AdlSize { int arr[5] = {}; };
int* begin(AdlSize& a) { return a.arr; }
int* end(AdlSize& a) { return a.arr + 5; }
unsigned long size(AdlSize&) { return 5; }

struct MemSize { unsigned short n() const { return 7; } int* begin() const { return nullptr; } int* end() const { return nullptr; } unsigned long size() const { return 7; } };

int main() {
  int a[6] = {1, 2, 3, 4, 5, 6};
  std::vector<int> v(4);
  int pr[10] = {};
  PtrRange prng{pr, pr + 10};
  AdlSize ad;
  std::printf("%zu %zu %zu %zu\n",
              (std::size_t)std::ranges::size(a),
              (std::size_t)std::ranges::size(v),
              (std::size_t)std::ranges::size(prng),
              (std::size_t)std::ranges::size(ad));
  static_assert(std::is_same_v<decltype(std::ranges::size(a)), std::size_t>);
  static_assert(std::is_same_v<decltype(std::ranges::size(v)), std::size_t>);
  // blank array has extent 3
  int b[3] = {};
  std::printf("%zu\n", (std::size_t)std::ranges::size(b));
  return 0;
}
