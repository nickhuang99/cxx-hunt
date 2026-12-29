constexpr int f(int x) { int r = 0; if (x) goto out; r = 5; out: return r; }
static_assert(f(1) == 0);
int main() { return f(1); }
