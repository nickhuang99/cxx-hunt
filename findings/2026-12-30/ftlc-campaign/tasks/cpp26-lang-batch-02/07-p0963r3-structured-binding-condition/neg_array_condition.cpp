int main() { int a[2] = {1, 2}; if (auto [x, y] = a) return x; return 0; }
