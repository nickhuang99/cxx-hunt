(..., void([] {
  static_assert([]<class T> {
    return requires(T v) { op(v); };
  }.template operator()<int>());
}));