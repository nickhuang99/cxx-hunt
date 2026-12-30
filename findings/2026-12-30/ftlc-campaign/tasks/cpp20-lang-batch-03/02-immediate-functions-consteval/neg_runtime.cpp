// calling an immediate function with a non-constant argument is ill-formed
consteval int sq(int x) { return x * x; }
int main() { int x = 3; return sq(x); }
