// P0595R2 counter-example/probe: a wrong static_assert depending on the wrong
// branch of std::is_constant_evaluated() must be rejected (is_constant_evaluated
// returns true during constant evaluation).  All three should reject.
#include <type_traits>
constexpr int f() { return std::is_constant_evaluated() ? 1 : 0; }
static_assert(f() == 0, "must fail: f() is constant-evaluated here");
int main() { return f(); }
