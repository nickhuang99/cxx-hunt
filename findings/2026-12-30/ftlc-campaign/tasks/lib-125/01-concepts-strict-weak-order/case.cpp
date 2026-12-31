#include <concepts>
#include <string>
struct ByLen { bool operator()(const std::string& a, const std::string& b) const { return a.size() < b.size(); } };
struct NotCmp { int operator()(int, int) const { return 0; } };
static_assert(std::strict_weak_order<ByLen, std::string, std::string>);
static_assert(!std::strict_weak_order<NotCmp, int, int>);
int main(){ return std::strict_weak_order<ByLen, std::string, std::string> ? 0 : 1; }
