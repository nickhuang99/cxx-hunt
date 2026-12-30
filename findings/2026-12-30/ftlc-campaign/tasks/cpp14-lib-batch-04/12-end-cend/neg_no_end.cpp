// negative probe: std::end requires a.end() or an array
#include <iterator>
struct NoEnd {};
int main() { NoEnd n; (void)std::end(n); return 0; }
