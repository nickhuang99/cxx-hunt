struct P {
  int m;
  int f() {
    return [&](this auto& self) { return m; }();
  }
};
int main() { P p{1}; return p.f(); }
