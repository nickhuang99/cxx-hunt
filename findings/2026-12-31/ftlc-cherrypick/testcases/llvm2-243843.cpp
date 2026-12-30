union U;
constexpr int foo(U *u);
union U {
  int a = foo(this);
};
constexpr int foo(U *u) {
  *u = {.a = 0};	
  return u->a;
}
U u = {};
