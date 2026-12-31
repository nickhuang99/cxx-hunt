#include <streambuf>
#include <cstdio>
struct B : std::streambuf {
    B() {}
    void setup(char* lo, char* hi) { setp(lo, hi); }
    int gptr_null() { return (int)(this->gptr() == 0); }
    int pptr_eq(char* p) { return (int)(pptr() == p); }
};
int main() {
    B b;
    char buf[8];
    b.setup(buf, buf + 8);
    std::printf("pptr=%d gptrnull=%d\n", b.pptr_eq(buf), b.gptr_null());
    return 0;
}
