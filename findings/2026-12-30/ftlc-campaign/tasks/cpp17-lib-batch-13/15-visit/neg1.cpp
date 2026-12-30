// neg1: std::visit requires the visitor be invocable for every alternative
#include <variant>
#include <string>
struct OnlyInt { int operator()(int x) const { return x; } };
int main(){ std::variant<int, std::string> v; return std::visit(OnlyInt{}, v); }
