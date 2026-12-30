#include <fstream>
#include <cstdio>
int main() {
    {
        std::ofstream o("fw_ifs_ctor.txt");
        o << "abc";
    }
    std::ifstream a("fw_ifs_ctor.txt");
    std::ifstream b(std::move(a));
    std::printf("open=%d moved=%d\n", (int)b.is_open(), (int)a.is_open());
    return 0;
}
