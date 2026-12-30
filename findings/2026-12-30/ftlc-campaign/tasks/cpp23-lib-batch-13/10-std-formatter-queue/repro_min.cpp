// std::formattable<std::queue<int>, char> must be true (C++23, P2286R8 / [queue.formatter]);
// gcc 16.2.0 / clang 23.1.7 print f=1 fstr=1; ftlc 0.5.5 prints f=0 fstr=0.
#include <format>
#include <queue>
#include <string>
#include <cstdio>
int main() {
    std::printf("f=%d\n", (int)std::formattable<std::queue<int>, char>);
    std::printf("fstr=%d\n", (int)std::formattable<std::queue<std::string>, char>);
    return 0;
}
