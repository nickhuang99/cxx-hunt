// N3648 — Initialized / generalized lambda captures (init-capture), C++14.
#include <cstdio>
#include <memory>
#include <utility>

struct Counter {
    int base = 10;
    auto make() { return [self = *this](int add) { return self.base + add; }; }
};

int main() {
    int x = 10;
    auto l1 = [y = x + 1] { return y; };                 // copy-init capture of expression
    auto l2 = [&z = x] { z += 5; return z; };            // reference init-capture
    auto l3 = [p = std::unique_ptr<int>(new int(7))] { return *p; };  // move-only object
    int arr[3] = {1, 2, 3};
    auto l4 = [a = arr] { return a[2]; };                // array copies into a member
    auto l5 = [s = "abc"] { return s[1]; };              // pointer to literal
    int v = 4;
    auto l6 = [m = std::move(v)](int k) { return m * k; };  // move an int
    auto l7 = [k = 3](auto a, auto b) { return a + b + k; }; // init-capture + generic lambda
    auto l8 = [n = 4](int m) { return [n](int k) { return n + k; }(m); };  // nested lambda uses outer init-capture
    Counter c;
    auto l9 = c.make();                                  // [self = *this]
    int a = l1(); int b = l2(); int e = l2();
    std::printf("l1=%d l2=%d e=%d l3=%d l4=%d l5=%c l6=%d l7=%d l8=%d l9=%d\n",
                a, b, e, l3(), l4(), l5(), l6(2), l7(1, 2), l8(1), l9(5));
    return 0;
}
