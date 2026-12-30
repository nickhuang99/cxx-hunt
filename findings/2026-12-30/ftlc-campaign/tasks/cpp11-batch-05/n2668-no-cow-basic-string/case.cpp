// N2668 Disallowing COW (copy-on-write) std::basic_string (C++11): copies are independent,
// ss operations invalidate only the iterator at/after the modified point, data() is
// null-terminated, swap is O(1) and iterators are not invalidated. Probe: after copying a
// string and mutating one copy, the other must NOT change (COW bug class), and the addresses
// reported by data() of a fresh copy differ from the original (non-COW storage).
#include <cstdio>
#include <string>
int main() {
    std::string a("hello");
    std::string b = a;
    b[0] = 'H';
    std::printf("a=%s b=%s\n", a.c_str(), b.c_str());
    const char* pa = a.data();
    const char* pb = b.data();
    std::printf("distinct=%d\n", (int)(pa != pb));
    // data() must be null-terminated at data()[size()]
    std::string c("abc");
    std::printf("nullterm=%d c=%s\n", (int)(c.data()[c.size()] == '\0'), c.data());
    return 0;
}
