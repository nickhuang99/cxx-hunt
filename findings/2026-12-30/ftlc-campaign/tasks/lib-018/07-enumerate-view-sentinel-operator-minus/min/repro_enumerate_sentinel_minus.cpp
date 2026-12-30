// min: enumerate_view over a sized non-common random access base: gcc/clang end() is a sentinel that
// supports operator-; ftlc common-ifies the base and its end() returns the iterator type (no operator-)
#include <ranges>
#include <cstdio>
#include <cstddef>
struct NCR {
  struct It {
    int* p;
    using value_type = int; using difference_type = std::ptrdiff_t;
    using iterator_concept = std::random_access_iterator_tag;
    using iterator_category = std::random_access_iterator_tag;
    int& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    It operator++(int) { It t = *this; ++p; return t; }
    It& operator--() { --p; return *this; }
    It operator--(int) { It t = *this; --p; return t; }
    It& operator+=(std::ptrdiff_t n) { p += n; return *this; }
    It& operator-=(std::ptrdiff_t n) { p -= n; return *this; }
    It operator+(std::ptrdiff_t n) const { return {p + n}; }
    It operator-(std::ptrdiff_t n) const { return {p - n}; }
    std::ptrdiff_t operator-(const It& o) const { return p - o.p; }
    int& operator[](std::ptrdiff_t n) const { return p[n]; }
    bool operator==(const It&) const = default;
    auto operator<=>(const It&) const = default;
  };
  struct Se { int* e; };
  friend bool operator==(const It& i, const Se& s) { return i.p == s.e; }
  friend std::ptrdiff_t operator-(const Se& s, const It& i) { return s.e - i.p; }
  friend std::ptrdiff_t operator-(const It& i, const Se& s) { return i.p - s.e; }
  int* b; int* e;
  It begin() const { return {b}; }
  Se end() const { return {e}; }
  std::ptrdiff_t size() const { return e - b; }
};
int main() {
  int xs[5]{10, 20, 30, 40, 50};
  NCR r{xs, xs + 5};
  auto e = std::views::enumerate(r);
  auto it = e.begin();
  auto se = e.end();
  std::printf("se-it=%ld it-se=%ld\n", (long)(se - it), (long)(it - se));
}
