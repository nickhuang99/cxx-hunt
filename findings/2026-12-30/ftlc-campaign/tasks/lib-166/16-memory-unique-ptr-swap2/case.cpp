#include <memory>
#include <utility>
#include <cstdio>
int main() {
    std::unique_ptr<int> a(new int(1)), b(new int(2));
    swap(a, b);
    std::printf("a=%d b=%d\n", *a, *b);
    return 0;
}
