  struct X {
    float f();
    int f() const;
  };
  void g(X x) {
    auto t = [x](auto) {decltype(x.f()) x1 = 1; return x1;}(1);
    float &tt = t;
  }
