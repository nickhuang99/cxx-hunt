struct S {
    int a[4];
};

constexpr int f(int i) {
    return __builtin_offsetof(S, a[i]);
}

constexpr auto x = f(0);

static_assert(__has_constexpr_builtin(__builtin_offsetof));
