// P0323R12: std::expected (+ P2549R1 monadic ops)
#include <expected>
#include <cstdio>
#include <string>
#include <utility>

std::expected<int, std::string> parse(int x) {
    if (x < 0) return std::unexpected("neg");
    return x * 2;
}

int main() {
    auto a = parse(5).and_then([](int v) { return std::expected<int, std::string>(v + 1); });
    auto b = parse(-1).transform([](int v) { return v * 10; }).or_else([](const std::string& e) {
        return std::expected<int, std::string>(e == "neg" ? -1 : -2);
    });
    std::expected<int, int> e = std::unexpected(7);
    std::expected<int, int> v = 3;
    std::expected<void, int> ev = std::unexpected(3);
    std::expected<void, int> ev2;
    int caught = 0;
    try { (void)v.value(); } catch (...) { caught = 1; }
    std::printf("a=%d b=%d has=%d err=%d val=%d ev_err=%d ev2=%d caught=%d\n",
                *a, *b, (int)e.has_value(), e.error(), *v, ev.error(), (int)ev2.has_value(), caught);
    return 0;
}
