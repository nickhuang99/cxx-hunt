[[deprecated("a", "b")]] int f() { return 0; }
[[deprecated(1)]] int g() { return 1; }
int main() { return f() + g(); }
