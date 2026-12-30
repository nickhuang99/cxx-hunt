// stack relational / three-way operators (C++20, [stack.nonmember] / P1614R2)
// why: C++20 adds operator<=> on stack (constrained to three_way_comparable
//      Container) and rewrites <, >, <=, >= in terms of it via the underlying container.
#include <stack>
#include <vector>
#include <deque>
#include <cstdio>
#include <compare>

struct NotThreeWay {          // only < ==, not three_way_comparable
  int v;
  friend bool operator==(NotThreeWay a, NotThreeWay b) { return a.v == b.v; }
  friend bool operator<(NotThreeWay a, NotThreeWay b) { return a.v < b.v; }
};
template <class T> concept HasSpaceship = requires(const std::stack<T>& a, const std::stack<T>& b) { a <=> b; };

int main() {
  std::stack<int> a, b, c;
  for (int v : {1, 2, 3}) a.push(v);
  for (int v : {1, 2, 3}) b.push(v);
  for (int v : {1, 2, 4}) c.push(v);
  std::printf("eq=%d ne=%d lt=%d gt=%d le=%d ge=%d\n",
              a == b, a != c, a < c, c > a, a <= b, a >= c);
  auto r = a <=> c;
  std::printf("spaceship_lt=%d eq=%d\n", (int)(r < 0), (int)((a <=> b) == 0));
  // stack over std::vector (vector<int> is three_way_comparable in C++20)
  std::stack<int, std::vector<int>> va, vb;
  va.push(1); va.push(5);
  vb.push(1); vb.push(2);
  std::printf("vec_lt=%d vec_sp=%d\n", va < vb, (int)((va <=> vb) > 0));
  // empty vs non-empty, and shorter stack is less (container-lexicographic)
  std::stack<int> e, one; one.push(9);
  std::printf("empty_lt=%d one_gt=%d\n", e < one, one > e);
  // The <=> overload is constrained to three_way_comparable<Container>; when
  // Container lacks <=> the expression still works via the [over.match.oper]
  // rewrite rule (<=> rewritten from <), which is what notthree_has_sp observes.
  std::printf("deque_int_has_sp=%d vec_int_has_sp=%d\n",
              (int)HasSpaceship<std::deque<int>>, (int)HasSpaceship<std::vector<int>>);
  std::stack<NotThreeWay, std::deque<NotThreeWay>> n1, n2;
  n1.push(NotThreeWay{1}); n2.push(NotThreeWay{2});
  std::printf("nothree_lt=%d notthree_has_sp=%d\n", n1 < n2,
              (int)requires(const std::stack<NotThreeWay, std::deque<NotThreeWay>>& x,
                            const std::stack<NotThreeWay, std::deque<NotThreeWay>>& y) { x <=> y; });
  return 0;
}
