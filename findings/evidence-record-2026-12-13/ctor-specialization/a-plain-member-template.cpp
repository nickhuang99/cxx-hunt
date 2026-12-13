struct T {
  template<int N> T(const char(&)[N]) {}
};
T t({"awoo"});
