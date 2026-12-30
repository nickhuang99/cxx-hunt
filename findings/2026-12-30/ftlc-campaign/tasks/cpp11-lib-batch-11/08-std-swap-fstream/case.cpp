// std::swap on basic_ifstream / basic_ofstream / basic_fstream (C++11)
#include <fstream>
#include <utility>
#include <cstdio>
int main() {
    {
        std::FILE* fp = std::fopen("ftlc_l11_fs.txt", "w");
        std::fputs("stream-data", fp);
        std::fclose(fp);
    }
    std::ifstream a("ftlc_l11_fs.txt");
    std::ifstream b;
    std::swap(a, b);
    std::printf("a_open=%d b_open=%d\n", (int)a.is_open(), (int)b.is_open());
    char buf[32] = {0};
    b.read(buf, 6);
    std::printf("b_read=[%s] gcount=%ld\n", buf, (long)b.gcount());
    std::ofstream o1("ftlc_l11_o1.txt"), o2("ftlc_l11_o2.txt");
    std::swap(o1, o2);
    o1 << "one";
    o2 << "two";
    o1.close(); o2.close();
    return 0;
}
