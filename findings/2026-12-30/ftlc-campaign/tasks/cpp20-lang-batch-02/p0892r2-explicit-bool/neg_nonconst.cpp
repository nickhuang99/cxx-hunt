// P0892R2 counter-example: the argument of explicit(...) must be a constant
// expression; a non-constant one is ill-formed.  All three should reject.
int n = 0;
struct X { explicit(n) X(int) {} };
int main() { X x(1); (void)x; return 0; }
