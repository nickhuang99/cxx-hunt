// P2186R2 negative probe: removed GC API must be rejected in C++23
#include <memory>
int main() {
    std::pointer_safety ps = std::get_pointer_safety();
    std::declare_reachable(nullptr);
    return (int)ps;
}
