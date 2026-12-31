// repro_char16_surrogate.cpp
#include <cstdio>
int main(){ const char16_t c = u'\U0001F600'; printf("%04x\n", (unsigned)c); return 0; }
