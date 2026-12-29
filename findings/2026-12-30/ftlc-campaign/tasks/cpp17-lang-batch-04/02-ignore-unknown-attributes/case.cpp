// FTLC C++17 language batch-04 · 02 Ignore unknown attributes (P0283R2, [dcl.attr.grammar])
// Why: a compiler must skip attributes it does not know ("All attributes unknown to an
//      implementation are ignored without causing an error", since C++17), so code can carry
//      vendor-specific hints without breaking other compilers.
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/attributes.html
//               (line: "All attributes unknown to an implementation are ignored without causing an error. (since C++17)")
#include <cstdio>

[[my_unknown_attr]]
[[vendor::attr]]
[[vendor::attr_with_args(1, "two", {3, 4}, (5 + 6))]]
int g = 7;

namespace [[unknown_ns_attr]] nsx {
int v = 1;
}

struct [[unknown_class_attr]] S {
    [[unknown_member_attr]] int m;
    int f() const { return m; }
};

enum class [[unknown_enum_attr]] E { A [[unknown_enumr_attr]], B };

void func([[maybe_unused]] int unused_param, [[unknown_param_attr]] int b) {
    std::printf("func %d\n", b);
}

struct [[deprecated]] Old {};  // standard attribute, no use -> no diagnostic

int main() {
    [[unknown_stmt_attr]] int local = 3;
    if (local == 3) [[unknown_if_attr]] {
        local += 1;
    }
    switch (local) [[unknown_switch_attr]] {
        case 4:
            std::printf("switch %d\n", local);
            break;
        default:
            break;
    }
    for (int i = 0; i < 1; ++i) [[unknown_loop_attr]] {
        std::printf("loop %d\n", i);
    }

    // multiple attributes in one specifier sequence, both unknown
    [[unknown_a, unknown_b]] int multi = 2;

    // attribute on a lambda's declaration? keep to declaration-statement and class/namespace/enum
    S s{5};
    std::printf("ns %d S %d E %d g %d multi %d\n", nsx::v, s.f(),
                static_cast<int>(E::B), g, multi);
    func(0, 42);

    // standard attributes still behave normally (unknown ones do not disturb them)
    int arr[4] = {1, 2, 3, 4};
    int r = 0;
    switch (arr[0]) {
        case 1:
            r += 1;
            [[fallthrough]];
        case 2:
            r += 2;
            break;
        default:
            break;
    }
    std::printf("fallthrough %d\n", r);
    return 0;
}
