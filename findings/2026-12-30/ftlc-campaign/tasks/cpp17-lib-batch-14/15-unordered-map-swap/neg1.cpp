// swap between unordered_map with different Hash type is ill-formed
#include <unordered_map>
struct H2 { std::size_t operator()(int x) const { return (std::size_t)x * 7; } };
int main() { std::unordered_map<int, int> a; std::unordered_map<int, int, H2> b; a.swap(b); return 0; }
