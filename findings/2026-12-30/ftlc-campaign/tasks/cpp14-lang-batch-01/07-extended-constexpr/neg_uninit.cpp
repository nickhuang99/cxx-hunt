// NEGATIVE: reading an uninitialized local in a constant expression is ill-formed.
constexpr int bad() { int x; return x; }
int main() { constexpr int y = bad(); return y; }
