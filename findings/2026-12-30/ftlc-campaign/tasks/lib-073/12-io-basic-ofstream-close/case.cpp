#include <fstream>
#include <cstdio>
int main() {
    std::ofstream f("fw_ofs_close.txt");
    f << "data";
    f.close();
    std::printf("open=%d fail=%d\n", (int)f.is_open(), (int)f.fail());
    return 0;
}
