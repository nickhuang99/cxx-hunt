// minimal repro (DIFF, C++11): a class with a brace-or-equal-initializer is NOT
// an aggregate in C++11 -> [dcl.init.aggr]/1. gcc=clang reject, ftlc accepts.
struct A { int x = 1; int y; };
int main() { A a = {1, 2}; return a.x + a.y; }
