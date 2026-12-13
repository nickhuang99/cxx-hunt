struct T {
  template<> T::T<5>(const char(&)[5]);   // spec BEFORE primary member template declared
  template<int N> T(const char(&)[N]) {}
};
