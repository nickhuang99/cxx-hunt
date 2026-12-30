struct Num { int n; constexpr operator int() const { return n; } };
struct S { int v = Num{1} + Num{2}; };
constexpr S before{};
constexpr int operator+(const Num&, const Num&) { return 9; }
constexpr S after{};
constexpr S paren = S();
static_assert(before.v == 3, "before");
static_assert(after.v == 3, "after");
static_assert(paren.v == 3, "paren");
