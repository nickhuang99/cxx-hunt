// [saferecl.hp.base] / P2530R3 (C++26, <hazard_pointer>):
//   template<class T, class D = default_delete<T>> class hazard_pointer_obj_base { public: void retire(D d = D()) noexcept; };
#include <hazard_pointer>
#include <cstdio>
struct Node : std::hazard_pointer_obj_base<Node> { int v = 7; };
int main() {
  Node* n = new Node;
  n->retire();
  std::printf("ok\n");
}
