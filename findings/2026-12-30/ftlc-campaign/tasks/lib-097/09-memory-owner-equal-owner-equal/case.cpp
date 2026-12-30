#include <memory>
#include <functional>
#include <cstdio>
int main() {
    std::owner_equal eq;
    std::shared_ptr<int> s = std::make_shared<int>(1);
    std::weak_ptr<int> w1 = s, w2 = s;
    std::printf("same=%d diff=%d\n", (int)eq(w1, w2), (int)eq(w1, std::weak_ptr<int>()));
    return 0;
}
