// emplace_hint forwards to pair<const int,int> ctor: one int argument has no matching ctor
#include <map>
int main() { std::multimap<int, int> m; m.emplace_hint(m.begin(), 1); return 0; }
