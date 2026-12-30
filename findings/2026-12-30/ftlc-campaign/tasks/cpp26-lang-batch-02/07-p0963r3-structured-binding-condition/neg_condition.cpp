// a structured-binding condition must be contextually convertible to bool
#include <utility>
int main() { auto p = std::pair(true, 5); if (auto [ok, v] = p) return v; return 0; }
