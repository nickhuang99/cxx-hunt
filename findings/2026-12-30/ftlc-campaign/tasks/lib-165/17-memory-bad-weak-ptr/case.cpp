#include <memory>
#include <cstdio>
int main() {
    try {
        std::weak_ptr<int> w;
        std::shared_ptr<int> s(w);
        std::printf("no_throw\n");
    } catch (const std::bad_weak_ptr& e) {
        std::printf("caught=%s\n", e.what() != 0 ? "yes" : "no");
    }
    return 0;
}
