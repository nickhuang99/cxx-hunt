// neg: CopyOnly (deleted move ctor) is not std::movable.
#include <concepts>
struct CopyOnly { CopyOnly() = default; CopyOnly(const CopyOnly&) = default; CopyOnly(CopyOnly&&) = delete; };
template <std::movable T> T run(T a) { return a; }
int main() { return (int)sizeof(run(CopyOnly{})); }
