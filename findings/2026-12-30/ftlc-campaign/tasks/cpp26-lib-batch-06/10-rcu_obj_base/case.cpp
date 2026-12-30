// [saferecl.rcu.base] / P2545R4 (C++26, <rcu>):
//   template<class T, class D = default_delete<T>> class rcu_obj_base { public: void retire(D d = D(), rcu_domain& dom = rcu_default_domain()) noexcept; };
#include <rcu>
#include <cstdio>
struct Node : std::rcu_obj_base<Node> { int v = 7; };
int main() {
  Node* n = new Node;
  std::printf("v=%d\n", n->v);
  n->retire();
  std::rcu_barrier();
}
