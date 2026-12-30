// std::basic_filebuf::swap(basic_filebuf&) member (C++11)
#include <fstream>
#include <cstdio>
int main() {
    {
        std::FILE* fp = std::fopen("ftlc_l11_sw.txt", "w");
        std::fputs("hello", fp);
        std::fclose(fp);
    }
    std::filebuf a, b;
    a.open("ftlc_l11_sw.txt", std::ios::in);
    std::printf("before a=%d b=%d\n", (int)a.is_open(), (int)b.is_open());
    a.swap(b);
    std::printf("after a=%d b=%d\n", (int)a.is_open(), (int)b.is_open());
    char buf[16] = {0};
    std::streamsize n = b.sgetn(buf, 5);
    std::printf("read from b n=%ld data=[%s]\n", (long)n, buf);
    b.close();
    std::printf("closed b=%d a=%d\n", (int)b.is_open(), (int)a.is_open());
    return 0;
}
