// std::to_wstring (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/to_wstring.html
#include <string>
#include <cstdio>
int main(){ std::wstring w = std::to_wstring(42); printf("%d %d\n", (int)w.size(), (int)(w[0] == L'4')); return 0; }
