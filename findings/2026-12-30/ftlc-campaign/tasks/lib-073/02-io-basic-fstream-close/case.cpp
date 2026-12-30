#include <fstream>
#include <cstdio>
int main() {
    std::fstream f("fw_fs_close.txt", std::ios::out);
    f << "1";
    f.close();
    std::printf("open=%d\n", (int)f.is_open());
    return 0;
}
