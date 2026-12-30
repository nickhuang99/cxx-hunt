#include <fstream>
#include <cstdio>
int main() {
    std::fstream a("fw_fs_assign.txt", std::ios::out);
    a << "q";
    std::fstream b;
    b = std::move(a);
    std::printf("open=%d\n", (int)b.is_open());
    b.close();
    return 0;
}
