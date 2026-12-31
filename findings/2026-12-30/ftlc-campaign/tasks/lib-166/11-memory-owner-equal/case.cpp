#include <memory>
#include <cstdio>
int main() {
    std::owner_equal eq;
    std::printf("eq=%d\n", (int)eq(std::shared_ptr<int>(), std::shared_ptr<int>()));
    return 0;
}
