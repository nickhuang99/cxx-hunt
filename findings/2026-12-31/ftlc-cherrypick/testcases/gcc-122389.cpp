template <int... Is> void f() {
  // - Clang/MSVC: OK
  // - GCC: error: operand of fold expression has no unexpanded
  //   parameter packs [-Wtemplate-body]
  // - EDG: error: fold expression does not refer to a parameter pack
  (..., []<int I = Is> {});
}