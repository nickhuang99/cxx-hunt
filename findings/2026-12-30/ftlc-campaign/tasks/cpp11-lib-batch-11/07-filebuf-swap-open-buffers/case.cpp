// deep probe: swap two OPEN output filebufs with pending put areas, then flush
#include <fstream>
#include <cstdio>
#include <cstring>
static void dump(const char* p) {
    std::FILE* fp = std::fopen(p, "r");
    char buf[64] = {0};
    size_t n = fp ? std::fread(buf, 1, sizeof(buf) - 1, fp) : 0;
    if (fp) std::fclose(fp);
    buf[n] = 0;
    std::printf("%s=[%s]\n", p, buf);
}
int main() {
    std::filebuf f1, f2;
    f1.open("ftlc_l11_p1.txt", std::ios::out | std::ios::trunc);
    f2.open("ftlc_l11_p2.txt", std::ios::out | std::ios::trunc);
    f1.sputn("AA", 2);
    f2.sputn("BB", 2);
    swap(f1, f2);           // f1 now holds f2's file/buffer and vice versa
    f1.sputn("cc", 2);      // goes to f2's original file (p2)
    f2.sputn("dd", 2);      // goes to f1's original file (p1)
    f1.close();
    f2.close();
    dump("ftlc_l11_p1.txt");
    dump("ftlc_l11_p2.txt");
    return 0;
}
