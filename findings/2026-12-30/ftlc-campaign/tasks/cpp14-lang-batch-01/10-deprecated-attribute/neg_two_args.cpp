// NEGATIVE: [[deprecated]] takes at most one string-literal argument.
[[deprecated("a", "b")]] int f() { return 0; }
int main() { return f(); }
