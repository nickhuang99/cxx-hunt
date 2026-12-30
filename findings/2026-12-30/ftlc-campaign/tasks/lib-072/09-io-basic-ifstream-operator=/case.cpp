#include <fstream>
#include <cstdio>
int main() {
    { std::ofstream o("fw_ifs_assign.txt"); o << "xyz"; }
    std::ifstream a("fw_ifs_assign.txt");
    std::ifstream b;
    b = std::move(a);
    int c = b.get();
    std::printf("open=%d c=%d\n", (int)b.is_open(), c);
    b.close();
    return 0;
}
