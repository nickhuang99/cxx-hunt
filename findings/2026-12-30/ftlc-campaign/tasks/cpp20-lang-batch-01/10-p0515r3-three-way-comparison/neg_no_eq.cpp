// defaulted <=> for a class with a member lacking <=> -> ill-formed (deleted)
#include <compare>
struct NoCmp { int v; bool operator==(const NoCmp&) const = default; };
struct Bad { NoCmp n; auto operator<=>(const Bad&) const = default; };
int main() { Bad a{}, b{}; return a < b; }
