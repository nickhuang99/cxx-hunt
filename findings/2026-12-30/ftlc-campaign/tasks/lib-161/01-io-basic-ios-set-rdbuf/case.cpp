#include <sstream>
#include <cstdio>
struct S : std::ostringstream {
    void attach(std::streambuf* p) { set_rdbuf(p); }
};
int main() {
    std::ostringstream src;
    src << "hey";
    S a;
    a.attach(src.rdbuf());
    std::printf("state=%d\n", (int)a.good());
    return 0;
}
