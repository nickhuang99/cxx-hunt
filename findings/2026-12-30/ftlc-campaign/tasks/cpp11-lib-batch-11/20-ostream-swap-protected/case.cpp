// protected basic_ostream::swap(basic_ostream&) (C++11) - swaps base state except rdbuf
#include <ostream>
#include <sstream>
#include <streambuf>
#include <cstdio>
struct Out : std::ostream {
    explicit Out(std::streambuf* b) : std::ostream(b) {}
    void expose_swap(std::ostream& o) { this->swap(o); }
};
int main() {
    std::stringbuf buf1, buf2;
    Out o1(&buf1), o2(&buf2);
    o1.fill('A'); o2.fill('B');
    o1.tie(&o2); o2.tie(0);
    o1.expose_swap(o2);
    std::printf("after swap fill1=%c fill2=%c\n", o1.fill(), o2.fill());
    std::printf("tie1_null=%d tie2_is_o1=%d\n", (int)(o1.tie() == 0), (int)(o2.tie() == &o1));
    std::printf("rdbuf_kept=%d %d\n", (int)(o1.rdbuf() == &buf1), (int)(o2.rdbuf() == &buf2));
    return 0;
}
