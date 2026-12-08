template<typename t>
struct type {
    using ty = decltype([] { return 0; }());
    template<ty v>
    auto static fn() { return v; }
};
auto main() -> int { return type<int>::fn<10>(); }
