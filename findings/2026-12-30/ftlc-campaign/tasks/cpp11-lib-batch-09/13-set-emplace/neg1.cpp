// neg1: emplace with a non-convertible argument (const char* for set<int>) -> must be rejected
#include <set>
int main() { std::set<int> s; s.emplace("text"); return 0; }
