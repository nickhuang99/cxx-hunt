// std::uncaught_exception (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/uncaught_exception.html
#include <exception>
#include <cstdio>
int main(){ printf("%d %d\n", (int)std::uncaught_exception(), std::uncaught_exceptions()); return 0; }
