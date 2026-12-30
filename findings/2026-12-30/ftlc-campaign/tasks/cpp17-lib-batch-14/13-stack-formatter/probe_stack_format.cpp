// C++23 std::format("{}", std::stack) — the feature itself (needs C++23; ftlc lacks formatter<stack>, known #1400)
#include <format>
#include <stack>
#include <string>
#include <cstdio>
int main() { std::stack<int> s; s.push(1); s.push(2); std::string x = std::format("{}", s); std::printf("[%s]\n", x.c_str()); return 0; }
