// 10-noexcept — positive penetrating case (N3050, C++11 [except.spec])
// Exercises: noexcept specifier (constant true/false), noexcept operator,
// noexcept move ctor enabling std::vector relocation, function pointer with
// noexcept spec, noexcept on a destructor, and the difference between
// accept-all and noexcept(false).
#include <cstdio>
#include <vector>
#include <utility>
#include <type_traits>

struct Throwing { Throwing() {} Throwing(const Throwing&) { std::printf("throwcopy\n"); } Throwing(Throwing&&) noexcept { std::printf("throwmove\n"); } };
struct Quiet { Quiet() {} Quiet(const Quiet&) { std::printf("quietcopy\n"); } Quiet(Quiet&&) noexcept { std::printf("quietmove\n"); } };

void good() noexcept {}
void maybe() noexcept(false) {}
void throws() noexcept(false) { throw 1; }
int throwing_fn() { throw 2; }

int main() {
    std::printf("noex %d %d %d %d %d %d\n",
                (int)noexcept(good()), (int)noexcept(maybe()), (int)noexcept(throws()),
                (int)noexcept(throwing_fn()), (int)noexcept(1 + 1), (int)noexcept(good));
    std::printf("ft %d %d %d\n", (int)std::is_nothrow_move_constructible<Quiet>::value,
                (int)std::is_nothrow_move_constructible<Throwing>::value,
                (int)std::is_nothrow_default_constructible<Quiet>::value);
    std::vector<Quiet> vq; vq.reserve(2);
    vq.push_back(Quiet()); vq.push_back(Quiet());
    std::vector<Throwing> vt; vt.reserve(2);
    vt.push_back(Throwing()); vt.push_back(Throwing());
    void (*fp)() noexcept = good;
    fp();
    bool caught = false;
    try { throws(); } catch (int) { caught = true; }
    std::printf("caught %d\n", (int)caught);
    return 0;
}
