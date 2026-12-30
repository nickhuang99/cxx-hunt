// swap between unordered_set with different Hash types is ill-formed
#include <unordered_set>
struct H2 { std::size_t operator()(int x) const { return (std::size_t)x * 7; } };
int main() { std::unordered_set<int> a; std::unordered_set<int, H2> b; a.swap(b); return 0; }
