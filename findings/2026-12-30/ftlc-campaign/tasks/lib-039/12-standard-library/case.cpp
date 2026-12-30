// C++ standard library (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/standard_library.html
#include <version>
#include <iterator>
#include <cstdio>
int main(){ int a[4]={1,2,3,4}; printf("%zu %ld %ld\n", std::size(a), (long)std::ssize(a), (long)sizeof(int)); return 0; }
