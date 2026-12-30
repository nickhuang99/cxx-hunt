
struct [[clang::trivial_abi]] S {
  int val;
  S(int v) : val(v) {}
  ~S() {}
};

int main()
{
  int cap = 10;
  auto lam = [cap](const S s) pre(cap > 0 && s.val > 0) {
    return s.val + cap;
  };
  return lam(S(5));
}
