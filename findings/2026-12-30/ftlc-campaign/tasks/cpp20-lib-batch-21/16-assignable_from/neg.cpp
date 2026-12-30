// neg: const int& is not assignable-from int (const-qualified target).
#include <concepts>
template <class L, class R> requires std::assignable_from<L, R> int asg(L l, R r) { return 0; }
int main() { const int ci = 1; return asg<const int&, int>(ci, 2); }
