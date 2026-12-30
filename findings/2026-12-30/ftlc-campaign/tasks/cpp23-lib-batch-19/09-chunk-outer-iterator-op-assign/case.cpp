// cpp23-lib-batch-19 / operator= (chunk_view::outer-iterator)
// page: ranges/chunk view/outer iterator/operator= | C++23 | paper: P2442R1
#include <ranges>
#include <vector>
#include <cstdio>
#include <utility>
struct IR {
  const char* p; const char* e;
  struct It {
    using value_type = char; using difference_type = std::ptrdiff_t;
    using iterator_concept = std::input_iterator_tag;
    const char* p{};
    char operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    void operator++(int) { ++p; }
    bool operator==(const It& o) const = default;
  };
  It begin() const { return {p}; } It end() const { return {e}; }
};
int main(){
  IR r{"ABCDEFGHIJ", "ABCDEFGHIJ"+10};
  auto ch = r | std::views::chunk(4);
  auto o1 = ch.begin();
  auto o2 = ch.begin();
  ++o2;
  o1 = std::move(o2);             // move assignment; o1 now at chunk 2 (index 4)
  auto blk = *o1;
  std::printf("o1=");
  for (char c : blk) std::printf("%c", c);
  std::printf("\n");
  return 0;
}
