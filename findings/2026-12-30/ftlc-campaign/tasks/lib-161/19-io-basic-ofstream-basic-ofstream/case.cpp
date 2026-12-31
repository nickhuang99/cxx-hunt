#include <fstream>
#include <cstdio>
int main() {
    std::ofstream a;
    std::ofstream b("fw_ofs_ctor.txt", std::ios::out | std::ios::trunc);
    b << "hi";
    b.close();
    std::ofstream c(std::move(b));
    std::printf("open=%d moved=%d\n", (int)c.is_open(), (int)b.is_open());
    return 0;
}
