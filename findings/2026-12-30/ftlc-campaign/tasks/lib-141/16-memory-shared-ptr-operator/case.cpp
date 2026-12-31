// note: cppreference mirror page missing locally; case written from the standard signature
#include <memory>
#include <cstdio>
int main() {
    auto p = std::make_shared<int>(41);
    *p += 1;
    std::printf("v=%d\n", *p);
    return 0;
}
