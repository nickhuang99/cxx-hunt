int n;
struct Y {
  Y() { if (++n == 2) throw "oops"; }
  ~Y() = delete;
};
int main() {
  try { new Y[2]; } catch (...) {}
}
