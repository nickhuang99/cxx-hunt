#include <queue>
#include <deque>
struct MyCont : std::deque<int> {
  bool operator<(const MyCont& o) const { return size() < o.size(); }
};
int main(){ std::queue<int, MyCont> a, b; (void)(a <=> b); }
