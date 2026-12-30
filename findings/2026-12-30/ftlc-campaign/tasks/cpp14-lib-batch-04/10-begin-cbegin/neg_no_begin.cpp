// negative probe: std::begin requires a.begin() or an array
#include <iterator>
struct NoBegin {};
int main() { NoBegin n; (void)std::begin(n); return 0; }
