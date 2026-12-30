struct E final { virtual int f() const { return 1; } };
struct H : E { int f() const override { return 2; } };
int main() { H h; return h.f(); }
