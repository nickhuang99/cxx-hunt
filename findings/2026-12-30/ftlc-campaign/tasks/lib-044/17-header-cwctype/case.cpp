// header <cwctype> (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/cwctype.html
#include <cwctype>
#include <cstdio>
int main(){ printf("%d %d\n", (int)(std::iswspace(L' ') != 0), (int)(std::towupper(L'a') == L'A')); return 0; }
