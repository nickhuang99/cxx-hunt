struct P {
  int m() { return 1; }
  int f() {
    auto rec = [&](this auto& self, int a) -> int { return m() + a; };
    return rec(3);
  }
};
int main() { P p; return p.f(); }
