// cpp23-lib-batch-18 / stack::push  [C++98 <stack>]
#include <stack>
#include <string>
#include <vector>
#include <cstdio>
struct MoveOnly {
  int v;
  explicit MoveOnly(int x): v(x) {}
  MoveOnly(const MoveOnly&) = delete;
  MoveOnly& operator=(const MoveOnly&) = delete;
  MoveOnly(MoveOnly&& o) noexcept : v(o.v) { o.v = -1; }
  MoveOnly& operator=(MoveOnly&& o) noexcept { v = o.v; o.v = -1; return *this; }
};
int main() {
  std::stack<int> s;
  int lv = 42;
  s.push(lv);        // (1) copy
  s.push(7);         // (2) rvalue
  s.push(++lv);      // rvalue continuation -> 43
  std::printf("top=%d size=%zu\n", s.top(), s.size());
  std::stack<int> copy = s;
  std::printf("copy_top=%d\n", copy.top());
  while (!s.empty()) { std::printf("%d ", s.top()); s.pop(); }
  std::printf("left=%d\n", (int)s.empty());
  std::stack<std::string> ss;
  std::string str = "hello";
  ss.push(str);
  ss.push(std::move(str));
  std::printf("ss=%zu,%zu,%s\n", ss.size(), str.size(), ss.top().c_str());
  std::stack<MoveOnly> mv;
  mv.push(MoveOnly{9});
  std::printf("mv=%d\n", mv.top().v);
  // custom container: vector<int> back() is push_back target
  std::stack<int, std::vector<int>> sv;
  sv.push(5); sv.push(6);
  std::printf("sv_top=%d sv_size=%zu\n", sv.top(), sv.size());
}
