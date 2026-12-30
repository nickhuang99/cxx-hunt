#include <cstdio>
constexpr int f(int x) { try { if (x) throw x; } catch (int e) { return e + 1; } return 0; }
constexpr int v = f(5);
int main() { std::printf("%d\n", v); return 0; }
