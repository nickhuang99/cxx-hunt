// neg1: hash<variant<T>> disabled when an alternative is not hashable
#include <variant>
#include <functional>
struct NoHash { bool operator==(const NoHash&) const { return true; } };
int main(){ std::hash<std::variant<NoHash>> h; return (int)h(std::variant<NoHash>{}); }
