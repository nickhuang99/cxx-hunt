constexpr int f(int x) { if (x) throw x; return 1; }
static_assert(f(0) == 1);
int main() { return 0; }
