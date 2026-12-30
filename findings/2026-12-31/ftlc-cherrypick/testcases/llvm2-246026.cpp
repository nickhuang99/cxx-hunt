constexpr int foo() { return 64; }
void* bar(int num) { return __builtin_alloca_with_align(num, foo()); }
