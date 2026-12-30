#include <initializer_list>
#include <iterator>
#include <cstdio>
int main() {
    std::initializer_list<int> il = {4, 5};
    auto d = std::end(il) - std::begin(il);
    std::printf("d=%ld last=%d\n", (long)d, *(std::end(il) - 1));
    return 0;
}
