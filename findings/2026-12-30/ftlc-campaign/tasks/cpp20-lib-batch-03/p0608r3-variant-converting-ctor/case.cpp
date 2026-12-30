// P0608R3 — DR17: A sane std::variant converting constructor
// cppreference: utility/variant/operator= and variant constructor notes:
//   * a conversion from pointer/array to bool is NOT considered
//   * narrowing arithmetic conversions are NOT considered
#include <variant>
#include <string>
#include <type_traits>
#include <cstdio>

int main() {
    // "abc" (const char[4]) must select std::string, never bool via array->pointer->bool
    std::variant<std::string, bool> v1 = "abc";
    std::variant<bool, std::string> v2 = "xyz";
    static_assert(!std::is_constructible_v<std::variant<bool>, int>, "narrowing int->bool excluded");
    static_assert(!std::is_constructible_v<std::variant<bool>, const char*>, "ptr->bool excluded");
    static_assert(std::is_constructible_v<std::variant<bool>, bool>);
    static_assert(std::is_constructible_v<std::variant<int, float>, double> == false,
                  "double->int/float both narrowing: ambiguous/excluded");
    static_assert(!std::is_constructible_v<std::variant<double, std::string>, int>,
                  "int->double is narrowing (list-init double x[]={int} is valid? no: int->double IS narrowing)");
    static_assert(std::is_constructible_v<std::variant<long, std::string>, int>,
                  "int->long is value-preserving: allowed");
    std::printf("v1=%s idx=%zu v2=%s idx=%zu\n",
                std::get<std::string>(v1).c_str(), v1.index(),
                std::get<std::string>(v2).c_str(), v2.index());
    return 0;
}
