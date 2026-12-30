void foo() {
  _Atomic auto L = [&](auto arg1) {};
  [&](auto arg2) { L.operator()(arg2); }(0);
}
