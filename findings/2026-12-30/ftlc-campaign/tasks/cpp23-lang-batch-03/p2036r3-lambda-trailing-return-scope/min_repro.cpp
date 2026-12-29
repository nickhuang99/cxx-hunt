int main() { auto f = [n = 1]() -> decltype(n) { return n; }; return f(); }
