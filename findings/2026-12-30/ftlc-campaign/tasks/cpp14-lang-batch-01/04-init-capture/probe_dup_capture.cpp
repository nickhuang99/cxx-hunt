// Probe: duplicate init-capture name. clang & ftlc reject; gcc 16.2.0 only warns (already captured) and compiles.
int main() { auto l = [a = 1, a = 2] { return a; }; return l(); }
