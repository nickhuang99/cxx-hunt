void f(int) {}
void call() {
    []() {
        [](const auto v)
            requires([]<typename T>(T v) { return !v; }(0))
        { return f(v); }(0);
    };
}
