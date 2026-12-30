#include <fstream>
#include <cstdio>
int main() {
    std::filebuf fb;
    fb.open("fw_fb_dtor.txt", std::ios::out);
    fb.sputn("abc", 3);
    std::printf("open=%d\n", (int)fb.is_open());
    return 0;
}
