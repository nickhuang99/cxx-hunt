// Text processing library (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string.html
#include <string>
#include <cstdio>
int main(){ std::string s = std::to_string(42); int v = std::stoi(s + "7"); printf("%s %d\n", s.c_str(), v); return 0; }
