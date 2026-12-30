template <class T> void f(T) {
  asm goto("" : : : : L);
L:
  ;
}
