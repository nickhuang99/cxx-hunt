// throw not caught inside constant evaluation is ill-formed.
constexpr int f(int b) { if (b == 0) throw 7; return b; }
constexpr int g() { return f(0); }   // throws during constant evaluation, not caught
int main() { constexpr int x = g(); return x; }
