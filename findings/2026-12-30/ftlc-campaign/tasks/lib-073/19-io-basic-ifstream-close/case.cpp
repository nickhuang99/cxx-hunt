#include <fstream>
#include <cstdio>
int main() {
    {
        std::ofstream o("fw_ifs_close.txt");
        o << "z";
    }
    std::ifstream f("fw_ifs_close.txt");
    int c = f.get();
    f.close();
    std::printf("c=%d open=%d\n", c, (int)f.is_open());
    return 0;
}
