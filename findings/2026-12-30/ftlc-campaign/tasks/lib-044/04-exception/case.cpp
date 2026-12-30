// std::exception (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/exception.html
#include <exception>
#include <cstdio>
struct MyErr : std::exception { const char* what() const noexcept override { return "mine"; } };
int main(){ try { throw MyErr(); } catch (const std::exception& e) { printf("%s\n", e.what()); } return 0; }
