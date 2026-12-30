// protected std::basic_streambuf::operator=(const basic_streambuf&) (C++11)
#include <streambuf>
#include <cstdio>
struct Buf : std::streambuf {
    char g[16];
    char p[16];
    Buf() { setg(g, g + 2, g + 10); setp(p, p + 1); }
    using std::streambuf::operator=;
    void expose_assign(const std::streambuf& o) { this->operator=(o); }
    int off_gb() const { return (int)(eback() - g); }
    int off_gp() const { return (int)(gptr() - g); }
    int off_ge() const { return (int)(egptr() - g); }
    int off_pb() const { return (int)(pbase() - p); }
    int off_pp() const { return (int)(pptr() - p); }
    int off_pe() const { return (int)(epptr() - p); }
};
int main() {
    Buf a, b;
    a.expose_assign(b);
    std::printf("b_offsets gb=%d gp=%d ge=%d pb=%d pp=%d pe=%d\n",
                b.off_gb(), b.off_gp(), b.off_ge(), b.off_pb(), b.off_pp(), b.off_pe());
    std::printf("same_offsets=%d\n", (int)(a.off_gp()==b.off_gp() && a.off_pp()==b.off_pp()));
    return 0;
}
