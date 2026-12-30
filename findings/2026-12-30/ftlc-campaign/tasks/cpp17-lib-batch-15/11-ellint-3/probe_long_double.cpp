// long double form of the same feature (C++17 *l named overload): known open #1374 (15 *l overloads missing in ftlc).
// Not counted as this batch's DIFF (already reported, see findings/.../cpp17-lib-batch-09/19-assoc-laguerre/issue-draft.md).
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::ellint_3l(0.5L, 0.5L, 1.0L)), long double>::value, "must return long double");
int main() { std::printf("%.4Lf\n", std::ellint_3l(0.5L, 0.5L, 1.0L)); return 0; }
