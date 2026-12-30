// P2136R3 std::invoke_r()
#include <functional>
#include <cstdio>
#include <string>
int add(int a, int b) { return a + b; }
int main() {
    int r = std::invoke_r<int>(add, 2, 3);
    short s = std::invoke_r<short>([](int x) { return x * 2; }, 21);
    auto l = [](int x) { return x + 1; };
    int m = std::invoke_r<int>(&std::string::size, std::string("abcd"));
    std::printf("%d %d %d\n", r, (int)s, m);
    std::printf("%d\n", (int)std::is_same_v<decltype(std::invoke_r<int>(add, 1, 1)), int>);
}
