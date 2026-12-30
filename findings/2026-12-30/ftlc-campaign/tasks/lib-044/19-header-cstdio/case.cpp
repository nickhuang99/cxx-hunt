// header <cstdio> (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/cstdio.html
#include <cstdio>
int main(){ char buf[16]; std::snprintf(buf, sizeof buf, "%d", 42); printf("%s\n", buf); return 0; }
