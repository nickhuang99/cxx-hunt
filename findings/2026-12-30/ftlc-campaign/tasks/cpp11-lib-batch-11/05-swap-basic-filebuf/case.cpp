// non-member swap(std::basic_filebuf&, std::basic_filebuf&) (C++11) via ADL + std::swap
#include <fstream>
#include <utility>
#include <cstdio>
#include <string>
static void writef(const char* p, const char* s) {
    std::FILE* fp = std::fopen(p, "w");
    std::fputs(s, fp);
    std::fclose(fp);
}
template <class T> void adl_swap(T& x, T& y) { using std::swap; swap(x, y); }
int main() {
    writef("ftlc_l11_swA.txt", "AAA");
    writef("ftlc_l11_swB.txt", "BBB");
    std::filebuf a, b;
    a.open("ftlc_l11_swA.txt", std::ios::in);
    b.open("ftlc_l11_swB.txt", std::ios::in);
    adl_swap(a, b);                       // non-member swap(std::basic_filebuf&, ...)
    char u[8] = {0}, v[8] = {0};
    a.sgetn(u, 3); b.sgetn(v, 3);
    std::printf("adl a=[%s] b=[%s]\n", u, v);
    std::swap(a, b);
    char w[8] = {0};
    a.sgetn(w, 3);
    std::printf("std::swap a=[%s]\n", w);
    return 0;
}
