// P0602R4 — DR17: std::variant and std::optional should propagate copy/move triviality
#include <variant>
#include <optional>
#include <string>
#include <type_traits>
#include <cstdio>

struct Trivial { int a; };
struct NonTrivial { std::string s; };

static_assert(std::is_trivially_copy_constructible_v<std::optional<int>>);
static_assert(std::is_trivially_move_constructible_v<std::optional<int>>);
static_assert(std::is_trivially_copy_assignable_v<std::optional<int>>);
static_assert(std::is_trivially_move_assignable_v<std::optional<int>>);
static_assert(std::is_trivially_destructible_v<std::optional<int>>);
static_assert(std::is_trivially_copy_constructible_v<std::optional<Trivial>>);
static_assert(!std::is_trivially_copy_constructible_v<std::optional<NonTrivial>>);

static_assert(std::is_trivially_copy_constructible_v<std::variant<int, double>>);
static_assert(std::is_trivially_move_constructible_v<std::variant<int, double>>);
static_assert(std::is_trivially_copy_assignable_v<std::variant<int, double>>);
static_assert(std::is_trivially_move_assignable_v<std::variant<int, double>>);
static_assert(std::is_trivially_destructible_v<std::variant<int, double>>);
static_assert(!std::is_trivially_copy_constructible_v<std::variant<int, NonTrivial>>);

int main() {
    std::optional<int> a = 5;
    std::optional<int> b = a;
    std::optional<int> e;            // disengaged
    std::optional<int> ec = e;
    std::variant<int, double> v = 3.5;
    std::variant<int, double> vc = v;
    std::variant<int, double> ve;    // valueless-by-exception is not needed; default holds int 0
    std::printf("b=%d e=%d ec_has=%d v=%.1f vc=%.1f ve=%d\n",
                *b, e.value_or(-1), (int)ec.has_value(),
                std::get<double>(v), std::get<double>(vc), std::get<int>(ve));
    return 0;
}
