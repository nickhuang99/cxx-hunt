struct type {
  using ty = decltype([] { return 0; }());
  template<ty v> static auto fn() { return v; }
};
int main() { return type::fn<10>(); }
