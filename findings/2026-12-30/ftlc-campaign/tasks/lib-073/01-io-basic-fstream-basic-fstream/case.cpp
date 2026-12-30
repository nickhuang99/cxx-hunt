#include <fstream>
#include <cstdio>
int main() {
    std::fstream a("fw_fs_ctor.txt", std::ios::in | std::ios::out | std::ios::trunc);
    a << "xy";
    a.seekg(0);
    int c = a.get();
    std::fstream b(std::move(a));
    std::printf("c=%d open=%d\n", c, (int)b.is_open());
    return 0;
}
