// a non-constructible mapped type (no ctor from the forwarded int) must be ill-formed
#include <map>
struct S { S() = delete; S(const S&) = delete; };
int main(){ std::map<int, S> m; m.try_emplace(1, 5); return (int)m.size(); }
