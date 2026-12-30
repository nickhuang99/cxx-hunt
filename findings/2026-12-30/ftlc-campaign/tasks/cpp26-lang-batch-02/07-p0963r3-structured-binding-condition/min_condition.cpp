// P0963R3: a structured binding declaration used as the if condition
struct R { bool ok; operator bool() const { return ok; } };
int main() { R r{true}; if (auto [ok] = r) return ok ? 0 : 1; return 0; }
