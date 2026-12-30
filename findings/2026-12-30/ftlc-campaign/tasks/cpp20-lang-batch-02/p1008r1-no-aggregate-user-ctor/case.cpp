// P1008R1 Prohibit aggregates with user-declared constructors (C++20)
// [why] Before C++20 a class with a user-declared constructor could still be an
// aggregate (if the ctor was deleted or was a user-provided defaulted ctor?);
// P1008R1 prohibits any user-declared constructor (cppreference
// language/aggregate_initialization.html).
#include <cstdio>
#include <type_traits>

struct Agg { int a, b; };                       // aggregate
struct Ctor { Ctor() = default; int a, b; };    // user-declared ctor -> NOT aggregate in C++20
struct Del { Del() = delete; int a, b; };       // user-declared ctor -> NOT aggregate
struct CtorUser { CtorUser(int) {} int a; };    // NOT aggregate

int main() {
    Agg a{1, 2};
    std::printf("%d %d ", (int)std::is_aggregate_v<Agg>, (int)std::is_aggregate_v<Ctor>);
    std::printf("%d %d ", (int)std::is_aggregate_v<Del>, (int)std::is_aggregate_v<CtorUser>);
    std::printf("%d %d\n", a.a, a.b);
    return 0;
}
