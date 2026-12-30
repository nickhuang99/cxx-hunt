// minimal: std::format (C++20, [format]) is usable under -std=c++17 in ftlc (gcc/clang reject)
#include <format>
#include <string>
int main() { std::string x = std::format("{}", 42); return (int)x.size(); }
