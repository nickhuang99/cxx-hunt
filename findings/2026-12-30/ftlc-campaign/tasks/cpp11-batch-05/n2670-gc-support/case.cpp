// N2670 Garbage Collection and Reachability-Based Leak Detection (library support) (C++11):
// the no-op GC library interface in <memory>: declare_reachable / undeclare_reachable /
// declare_no_pointers / undeclare_no_pointers / get_pointer_safety / pointer_safety enum.
// Implementations with no GC provide no-op definitions (gcc/clang both are no-op).
#include <cstdio>
#include <memory>
int main() {
    int* p = new int(7);
    std::declare_reachable(p);
    void* q = std::undeclare_reachable(p);
    std::declare_no_pointers(reinterpret_cast<char*>(p), sizeof(int));
    std::undeclare_no_pointers(reinterpret_cast<char*>(p), sizeof(int));
    std::pointer_safety ps = std::get_pointer_safety();
    const bool ok = (q == p) && (ps == std::pointer_safety::relaxed ||
                                 ps == std::pointer_safety::preferred ||
                                 ps == std::pointer_safety::strict);
    std::printf("ptr_safety=%d ok=%d val=%d\n", (int)ps, (int)ok, *p);
    delete p;
    return 0;
}
