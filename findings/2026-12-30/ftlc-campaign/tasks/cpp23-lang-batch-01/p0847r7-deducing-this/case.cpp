// P0847R7: Explicit object member functions ("deducing this") (C++23)
// Why: a member function could not name its own object type generically, so
// CRTP and const/non-const overload quadruples were needed. With an explicit
// object parameter (`this Self`), the object type is deduced — enabling
// recursive lambdas and single body for &, const&, &&.
#include <cstdio>
#include <utility>

struct Counter {
    int v = 0;
    // explicit object parameter, deduces constness/value category
    const char* kind(this const Counter&) { return "const_lref"; }
    const char* kind(this Counter&)       { return "lref"; }
    int&& take(this Counter&& self)       { return std::move(self.v); }
};

int main() {
    // recursive lambda without std::function
    auto fib = [](this auto self, int n) -> int {
        return n < 2 ? n : self(n - 1) + self(n - 2);
    };
    Counter c;
    const Counter& cc = c;
    auto r1 = c.kind();
    auto r2 = cc.kind();
    int moved = Counter{7}.take();
    std::printf("fib=%d k1=%s k2=%s moved=%d\n", fib(10), r1, r2, moved);
    return 0;
}
