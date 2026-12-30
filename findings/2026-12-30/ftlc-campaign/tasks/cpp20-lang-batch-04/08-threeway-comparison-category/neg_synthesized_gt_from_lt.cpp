// Negative probe around P1186R3 / C++20 [over.match.oper]/3.4.2:
// a class defining only operator< must NOT get operator> (or <=, >=) synthesized.
// Rewritten candidates for relational operators come from operator<=> only, never from operator<.
#include <cstdio>
struct A { int v; bool operator<(const A& o) const { return v < o.v; } };
int main(){ A a{2}, b{1}; printf("%d %d %d\n", a > b, a >= b, a <= b); return 0; }
