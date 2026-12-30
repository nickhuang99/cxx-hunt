#include <unordered_map>
int main() { std::unordered_map<int, int> m{{1, 1}}; auto h = m.extract(1, 2); (void)h; return 0; }
