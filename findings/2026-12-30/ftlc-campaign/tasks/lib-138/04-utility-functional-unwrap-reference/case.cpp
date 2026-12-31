#include <functional>
#include <type_traits>
#include <cstdio>
int main() {
    std::printf("rw=%d plain=%d rr=%d\n",
        (int)std::is_same_v<std::unwrap_reference_t<std::reference_wrapper<int>>, int&>,
        (int)std::is_same_v<std::unwrap_reference_t<int>, int>,
        (int)std::is_same_v<std::unwrap_ref_decay_t<std::reference_wrapper<int>>, int>);
    return 0;
}
