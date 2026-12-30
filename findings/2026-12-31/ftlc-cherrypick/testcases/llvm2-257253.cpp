struct B { void g(); };
struct D : B {
  using B::g;
  int g;
};
int main() {}
