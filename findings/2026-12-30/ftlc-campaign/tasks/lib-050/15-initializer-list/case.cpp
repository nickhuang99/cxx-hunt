// std::initializer_list (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/initializer_list.html
#include <initializer_list>
#include <cstdio>
int sum(std::initializer_list<int> l){ int s=0; for (int x : l) s += x; return s; }
int main(){ std::initializer_list<int> l{1,2,3}; printf("%zu %d\n", l.size(), sum({4,5})); return 0; }
