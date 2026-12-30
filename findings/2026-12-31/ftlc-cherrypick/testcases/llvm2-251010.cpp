struct N {
  N() : {}
  struct Func {
    template <typename F> Func(F) {}
  };
  Func func{[n = N{}] {}};
};
