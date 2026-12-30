#include <queue>
#include <deque>
// A queue container that satisfies the queue Container requirements but has NO operator<=>
// -> it is not std::three_way_comparable. [queue.ops]/7 only exists for three_way_comparable
// Container, so `q1 <=> q2` must be ill-formed (gcc/clang reject).
struct MyCont {
  std::deque<int> d;
  using value_type = int; using size_type = unsigned long; using reference = int&; using const_reference = const int&;
  int& back() { return d.back(); }  const int& back() const { return d.back(); }
  int& front() { return d.front(); } const int& front() const { return d.front(); }
  bool empty() const { return d.empty(); } size_type size() const { return d.size(); }
  void push_back(const int& x) { d.push_back(x); } void pop_front() { d.pop_front(); }
  friend bool operator==(const MyCont& a, const MyCont& b) { return a.d == b.d; }
  friend bool operator<(const MyCont& a, const MyCont& b) { return a.d < b.d; }
};
int main() {
  std::queue<int, MyCont> a, b;
  a.push(1); b.push(2);
  auto c = a <=> b;      // ftlc accepts (uses <), gcc/clang reject (no three_way_comparable)
  return c < 0;
}
