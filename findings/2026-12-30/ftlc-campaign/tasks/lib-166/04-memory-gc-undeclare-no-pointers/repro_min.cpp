#include <memory>
#include <cstdio>
int main() {
    char buf[8];
    std::declare_no_pointers(buf, sizeof buf);
    std::undeclare_no_pointers(buf, sizeof buf);
    std::printf("ok\n");
    return 0;
}
