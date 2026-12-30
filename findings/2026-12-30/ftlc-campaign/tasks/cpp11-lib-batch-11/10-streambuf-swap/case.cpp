// protected std::basic_streambuf::swap(basic_streambuf&) (C++11)
#include <streambuf>
#include <cstdio>
struct Buf : std::streambuf {
    char g[16];
    Buf() { setg(g, g + 1, g + 5); }
    void expose_swap(std::streambuf& o) { this->swap(o); }
    bool owns(const char* p) const { return p >= g && p < g + 16; }
    const char* eb() { return eback(); }
    long avail() { return (long)in_avail(); }
};
int main() {
    Buf a, b;
    a.expose_swap(b);
    std::printf("a_in_b=%d b_in_a=%d\n", (int)b.owns(a.eb()), (int)a.owns(b.eb()));
    std::printf("avail a=%ld b=%ld\n", a.avail(), b.avail());
    std::printf("same_loc=%d\n", (int)(a.getloc() == b.getloc()));
    return 0;
}
