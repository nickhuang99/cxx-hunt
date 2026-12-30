template <typename> void fn1() {
  [] (decltype([]{})) {};
}
void fn2() { fn1<void>; }
