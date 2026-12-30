// N1986 negative: a delegating cycle C() -> C(int) -> C() is ill-formed
struct C { C() : C(1) {} C(int) : C() {} };
int main(){ C c; return 0; }
