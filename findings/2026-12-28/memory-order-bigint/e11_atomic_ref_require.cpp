#include <atomic>
#include <cstdint>
#include <string>
#include <iostream>
struct NotTriviallyCopyable {
    std::string s;
    int v;
};
struct Big { uint64_t w[2]; };
int main() {
    Big b{{1,2}};
    std::atomic_ref<Big> r(b);        // compiles: trivially copyable, 16 bytes
    std::cout << "atomic_ref<Big> ok, lock_free=" << r.is_lock_free() << '\n';
    // NotTriviallyCopyable n; std::atomic_ref<NotTriviallyCopyable> bad(n); // <- compile error (see .err)
    return 0;
}
