template<typename t> struct type {
  using ty = decltype([] { return 0; }());
};
int main() { return sizeof(type<int>::ty) > 0 ? 0 : 1; }
