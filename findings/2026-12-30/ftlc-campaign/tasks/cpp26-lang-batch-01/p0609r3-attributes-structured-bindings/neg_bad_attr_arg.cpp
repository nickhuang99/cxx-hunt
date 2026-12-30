struct P { int x, y; };
int main() { auto [a [[nodiscard(1)]], b] = P{1, 2}; return b - 2; }
