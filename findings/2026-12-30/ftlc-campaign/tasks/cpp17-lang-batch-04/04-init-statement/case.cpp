// FTLC C++17 language batch-04 · 04 Init-statements for if and switch (P0305R1, [stmt.if]/[stmt.switch])
// Why: confine a variable to the controlling statement (the "if (auto it = m.find(k); it != m.end())" idiom),
//      and run a setup expression whose scope ends with the statement.
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/if.html (init-statement, since C++17)
//               /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/switch.html
#include <cstdio>
#include <utility>
#include <vector>

int calls = 0;
int next() {
    return ++calls;
}

struct Lock {
    int id;
    explicit Lock(int i) : id(i) { std::printf("lock %d\n", id); }
    ~Lock() { std::printf("unlock %d\n", id); }
};

int main() {
    // 1) declaration as init-statement; the name is visible in the condition and branches
    if (int x = next(); x == 1) {
        std::printf("if_decl %d\n", x);
    }
    // 2) expression statement as init-statement
    int y = 0;
    if (calls = 10; y == 0) {
        std::printf("if_expr calls=%d\n", calls);
    }
    // 3) switch with an init-statement; init variable lives in the switch's scope (all cases)
    switch (int s = next(); s) {
        case 1:
            std::printf("switch_case1 s=%d\n", s);
            break;
        case 2:
            std::printf("switch_case2\n");
            break;
        default:
            std::printf("switch_default\n");
            break;
    }
    // 4) init-statement combined with a condition declaration (the if-with-initializer idiom)
    std::vector<int> v = {1, 2, 3};
    if (auto it = v.begin(); it != v.end() && *it == 1) {
        std::printf("vector_first %d\n", *it);
    }
    // 5) init-statement running a side-effecting object: destructor runs at end of the if
    if (Lock lk(3); lk.id == 3) {
        std::printf("using_lock %d\n", lk.id);
    }
    std::printf("after_if\n");

    // 6) init-statement may shadow an outer name (its scope is the if statement's own scope)
    int shadow = 100;
    if (int shadow = 5; shadow == 5) {
        std::printf("shadow_inner %d\n", shadow);
    }
    std::printf("shadow_outer %d\n", shadow);

    // 7) structured binding as init-statement (C++17 composition)
    std::pair<int, int> pr{4, 9};
    if (auto [lo, hi] = pr; lo < hi) {
        std::printf("sb_init %d %d\n", lo, hi);
    }
    // 8) else branch shares the init-statement's scope
    if (int e = 0; e) {
        std::printf("bad\n");
    } else {
        std::printf("else_sees %d\n", e);
    }
    return 0;
}
