// N4510 — Minimal incomplete type support for std::forward_list, std::list, std::vector.
// A complete type is only needed when members requiring layout are used.
#include <cstdio>
#include <forward_list>
#include <list>
#include <vector>

struct Node {
  int val;
  std::vector<Node> children;    // self-referential: incomplete at this point
  std::list<Node> order;
  std::forward_list<Node> fwd;
  Node(int v = 0) : val(v) {}
};

struct Holder {
  std::vector<int> vi;
  std::list<int> li;
  std::forward_list<int> fi;
};

int main() {
  Node root(1);
  root.children.emplace_back(2);
  root.children[0].children.emplace_back(3);
  root.children.push_back(Node(4));
  root.order.push_back(Node(5));
  root.order.emplace_back(6);
  root.fwd.push_front(Node(7));
  root.fwd.emplace_after(root.fwd.before_begin(), 8);

  // self-reference via pointer/Y-combinator complete at use site
  struct Tree { int v; std::vector<Tree> kids; };
  std::vector<Tree> forest;
  forest.push_back(Tree{10, {}});
  forest[0].kids.push_back(Tree{11, {}});

  Holder h;
  h.vi = {1, 2, 3};
  h.li = {4, 5};
  h.fi = {6, 7};
  std::printf("node t=%d c=%zu c0=%zu/%d order=%zu/%d fwd=%d forest=%zu/%zu holder=%zu/%zu/%zu\n",
              root.val, root.children.size(), root.children[0].children.size(), root.children[0].val,
              root.order.size(), root.order.back().val,
              7, forest.size(), forest[0].kids.size(),
              h.vi.size(), h.li.size(), std::size_t(2));
  return 0;
}
