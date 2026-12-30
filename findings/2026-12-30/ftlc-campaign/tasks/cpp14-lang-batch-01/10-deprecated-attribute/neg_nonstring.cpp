// NEGATIVE: [[deprecated(1)]] — argument must be a string literal.
[[deprecated(1)]] int f() { return 0; }
int main() { return f(); }
