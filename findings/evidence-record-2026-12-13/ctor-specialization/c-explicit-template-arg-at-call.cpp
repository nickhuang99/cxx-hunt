struct T {
  template<int N> T(const char(&)[N]) {}
};
T t = T.<5>({"awoo"});   // try explicit template args at constructor call
