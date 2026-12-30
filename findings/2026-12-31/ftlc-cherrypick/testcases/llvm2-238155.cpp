class C {};

void foo(C *bar) {
  __clang_svint32x4_t *baz;
  baz = bar;
}
