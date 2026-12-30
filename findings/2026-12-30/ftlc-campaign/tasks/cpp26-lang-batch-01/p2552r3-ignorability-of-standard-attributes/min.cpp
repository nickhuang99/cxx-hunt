// minimal: a '[[nodiscard(...)]]' with a non-string argument must be diagnosed (P2552R3)
[[nodiscard(1)]] int f();
int main() { return 0; }
