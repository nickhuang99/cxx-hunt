// std::formatter<std::queue<int, std::deque<int>>, char> must exist (C++23, P2286R8 / [queue.formatter]).
// std::format("{}", q) -> "[1, 2]" on gcc 16.2.0 / clang 23.1.7 (libstdc++ 16.2.0); ftlc 0.5.5 rejects.
#include <format>
#include <queue>
#include <string>
#include <cstdio>
int main() {
    std::queue<int> q;
    q.push(1);
    q.push(2);
    std::string s = std::format("{}", q);
    std::printf("int=[%s]\n", s.c_str());
    return 0;
}
