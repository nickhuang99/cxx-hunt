#pragma omp begin declare variant match(implementation = {vendor(llvm)})

struct S {
  int *p = new int(42);
  consteval S foo() const { return S{}; }
};

consteval const S &bar(const S &&s) { return s; }

void baz() {
  constexpr S s{nullptr};
  {
    S s1 = S().foo();
  }
  {
    S s2 = bar(S());
  }
}
