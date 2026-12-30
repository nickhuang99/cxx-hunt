// P0962R1 counter-example: only a member end() exists (no member begin(), no
// ADL begin/end pair) -> member interpretation is not used -> range-for is
// ill-formed.
struct R { int end() const { return 0; } int a = 1; };
int main() { int s = 0; for (int v : R{}) s += v; return s; }
