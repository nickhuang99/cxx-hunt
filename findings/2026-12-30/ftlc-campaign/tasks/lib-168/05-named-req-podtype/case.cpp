#include <type_traits>
#include <cstdio>
struct Pod { int a; int b; };
struct NonPod { int a; NonPod() : a(0) {} };
int main() {
    std::printf("pod=%d nonpod=%d triv=%d sl=%d\n", (int)std::is_pod<Pod>::value,
                (int)std::is_pod<NonPod>::value, (int)std::is_trivial<Pod>::value,
                (int)std::is_standard_layout<Pod>::value);
    return 0;
}
