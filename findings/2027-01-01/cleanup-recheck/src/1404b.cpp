#include <queue>
#include <deque>
#include <compare>
struct MyCont : std::deque<int> {
  bool operator<(const MyCont& o) const { return size() < o.size(); }
};
int main(){ std::queue<int, MyCont> a, b; auto c = a <=> b; (void)c; }
