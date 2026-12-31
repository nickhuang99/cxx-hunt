#include <fstream>
#include <cstdio>
int main() {
    std::ofstream a("fw_ofs_assign.txt", std::ios::out);
    a << "data";
    std::ofstream b;
    b = std::move(a);
    std::printf("open=%d fail=%d\n", (int)b.is_open(), (int)b.fail());
    b.close();
    return 0;
}
