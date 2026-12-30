#include <span>
#include <cstdio>
#include <array>
#include <vector>
#include <cstddef>
void sum(std::span<const int> s, int& total, std::size_t& n){ for (int v : s) total += v; n = s.size(); }
int main(){
  int arr[5] = {1,2,3,4,5};
  std::span<int> sp(arr);
  std::printf("sp=%zu %d front=%d back=%d\n", sp.size(), sp[2], sp.front(), sp.back());
  sp[1] = 20; std::printf("mod=%d\n", arr[1]);
  auto sub = sp.subspan(2, 2); std::printf("sub=%zu %d %d\n", sub.size(), sub[0], sub[1]);
  auto first = sp.first(3); auto last = sp.last(2); std::printf("fl=%zu %zu\n", first.size(), last.size());
  std::printf("bytes=%zu asbytes=%zu\n", sp.size_bytes(), std::as_bytes(sp).size());
  auto wb = std::as_writable_bytes(sp); wb[0] = std::byte{0xFF}; std::printf("wb=%d\n", arr[0]);
  int total=0; std::size_t n=0; sum(sp, total, n); std::printf("sum=%d n=%zu\n", total, n);
  std::array<int,3> a3{7,8,9}; std::span<int,3> fixed(a3); std::printf("fixed=%zu %d dync=%d\n", fixed.size(), fixed[1], (int)(std::dynamic_extent == std::size_t(-1)));
  std::vector<int> v{10,20,30}; std::span<int> sv(v); std::printf("vec=%zu %d empty=%d\n", sv.size(), sv.back(), (int)std::span<int>{}.empty());
  std::span<int> e; std::printf("e=%zu first=%d\n", e.size(), (int)e.first(0).size());
  const auto cs = std::span<const int, 3>(a3); std::printf("const=%d\n", cs[2]);
  std::span<const int> csp = sp; std::printf("conv=%zu\n", csp.size());
  std::printf("subspan_end=%d\n", (int)(sp.subspan(5).size()));
}
