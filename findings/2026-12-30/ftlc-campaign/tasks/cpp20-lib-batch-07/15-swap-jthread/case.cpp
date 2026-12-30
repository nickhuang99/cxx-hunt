// 15 swap(std::jthread) (P0660R10)
// cppreference: .../en/cpp/thread/jthread/swap2.html
// Why: constant-time, noexcept exchange of the two jthreads' handles + stop sources.
#include <thread>
#include <cstdio>
#include <utility>
#include <type_traits>

int main() {
    std::thread::id id1, id2;
    {
        std::jthread a([]{});
        std::jthread b;
        id1 = a.get_id(); id2 = b.get_id();
        printf("pre=%d %d\n", (int)a.joinable(), (int)b.joinable());
        swap(a, b);
        printf("post=%d %d\n", (int)a.joinable(), (int)b.joinable());
        // boundary: the id travels with the swapped handle
        printf("id=%d\n", (int)(b.get_id() == id1 && a.get_id() == id2));
        printf("nothrow=%d\n", (int)std::is_nothrow_swappable_v<std::jthread>);
    }

    // boundary: member jthread::swap is noexcept and self-swap is safe
    {
        std::jthread c([]{});
        c.swap(c);
        printf("self=%d\n", (int)c.joinable());
    }
    return 0;
}
