// P2242R3: non-literal variables, labels, and goto statements in constexpr functions
struct NonLit { NonLit() : v(42) {} ~NonLit() { v = 0; } int v; };

// (1) non-literal variable inside a constexpr function (allowed since C++23;
//     usable at runtime; constant evaluation only if the object is not odr-used
//     in a way a constant expression forbids)
constexpr int f_nonlit(bool b) {
  if (b) { NonLit n; return n.v; }
  return 7;
}
// (2) goto and labels inside a constexpr function (definition is valid in C++23,
//     but hitting the goto during constant evaluation is still not a core constant expression)
constexpr int f_goto(int x) {
  if (x > 10) goto big;
  return x;
big:
  return x * 2;
}
int main() {
  int r = f_goto(3) + f_goto(20) + f_nonlit(true) + f_nonlit(false);
  return (r == 3 + 40 + 42 + 7) ? 0 : 1;
}
