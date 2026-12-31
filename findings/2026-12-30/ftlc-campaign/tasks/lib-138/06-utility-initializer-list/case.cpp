#include <initializer_list>
#include <cstdio>
int sum(std::initializer_list<int> l) { int s = 0; for (int v : l) s += v; return s; }
int main() {
    std::initializer_list<int> il = {1, 2, 3, 4};
    std::printf("sum=%d size=%d nonnull=%d\n", sum(il), (int)il.size(), (int)(il.begin() != il.end()));
    std::initializer_list<int> nil{};
    std::printf("empty_size=%d empty_begin=%d\n", (int)nil.size(), (int)(nil.begin() == nil.end()));
    return 0;
}
