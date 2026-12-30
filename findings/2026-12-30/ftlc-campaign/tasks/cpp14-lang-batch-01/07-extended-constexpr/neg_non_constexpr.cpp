// NEGATIVE: a constexpr function calling a non-constexpr function cannot be
// evaluated as a constant expression.
int runtime_only(int x) { return x + 1; }
constexpr int bad(int x) { return runtime_only(x); }
int main() { constexpr int y = bad(1); return y; }
