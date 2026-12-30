auto L = [](this auto self, auto... args) {
  [self]<typename... Ts>(Ts... ts) {
    [&]<typename... Us>(Us... us) { self(ts..., us...); }(ts...)
  }(args...);
}(0);
