// swap between multimap with different Compare type is ill-formed
#include <map>
#include <functional>
int main() { std::multimap<int, int> a; std::multimap<int, int, std::greater<int>> b; a.swap(b); return 0; }
