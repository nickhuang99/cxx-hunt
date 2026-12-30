#include <memory>
#include <cstdio>
int main() {
    std::auto_ptr<int> a(new int(5));
    std::printf("a=%d\n", *a);
    std::auto_ptr<int> b = a;
    std::printf("a_null=%d b=%d\n", (int)(a.get() == 0), *b);
    return 0;
}
