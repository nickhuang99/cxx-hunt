return [](auto y) noexcept(noexcept(g(x, y))) {
    return 1;
};