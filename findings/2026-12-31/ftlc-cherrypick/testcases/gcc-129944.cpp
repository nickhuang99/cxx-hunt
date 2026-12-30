
struct Inc {
  mutable int i = 0;
  constexpr int inc () const { return ++i; }
};
constexpr int f () {
  Inc a{};
  contract_assert (a.inc () == 99);
  return a.i;
}
static_assert (f () == 1);
