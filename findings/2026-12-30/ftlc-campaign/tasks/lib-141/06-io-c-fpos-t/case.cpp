#include <cstdio>
#include <ios>
int main() {
    std::fpos_t p;
    std::FILE* f = std::tmpfile();
    std::fputs("hello", f);
    std::fgetpos(f, &p);
    std::fsetpos(f, &p);
    int c = std::fgetc(f);
    std::fclose(f);
    std::streampos sp(0);
    std::printf("c=%c pos=%d zero=%d\n", (char)c, (int)sp, (int)(sp == std::streampos(0)));
    return 0;
}
