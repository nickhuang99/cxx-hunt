#include <fstream>
#include <locale>
#include <cstdio>
struct F : std::filebuf {
    void do_imbue(const std::locale& l) { imbue(l); }
};
int main() {
    F fb;
    fb.open("fw_fb_imbue.txt", std::ios::out);
    fb.do_imbue(std::locale::classic());
    std::printf("name=%s\n", fb.getloc().name().c_str());
    return 0;
}
