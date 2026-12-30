// P2186R2 Remove Garbage Collection and Reachability-Based Leak Detection (library support)
// The removed names must NOT be declared: four direct-name probes must all be ill-formed.
#include <memory>
#include <cstdio>
int main() {
#if defined(PROBE_GET_POINTER_SAFETY)
    (void)std::get_pointer_safety();
#elif defined(PROBE_DECLARE_REACHABLE)
    std::declare_reachable((void*)0);
#elif defined(PROBE_UNDECLARE_REACHABLE)
    std::undeclare_reachable((void*)0);
#elif defined(PROBE_DECLARE_NO_POINTERS)
    std::declare_no_pointers((char*)0, 0);
#elif defined(PROBE_POINTER_SAFETY)
    std::pointer_safety x = std::pointer_safety::precise;
    (void)x;
#else
#ifdef __STDCPP_GC_SUPPORT
    int gc_macro = 1;
#else
    int gc_macro = 0;
#endif
    std::printf("gc_removed_ok=1 gc_macro=%d\n", gc_macro);
#endif
}
