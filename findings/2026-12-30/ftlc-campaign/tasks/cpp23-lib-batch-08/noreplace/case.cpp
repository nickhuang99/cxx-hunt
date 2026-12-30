#include <fstream>
#include <system_error>
#include <cstdio>
#include <cerrno>
int main(){
    const char* p = "norep_test.tmp";
    std::remove(p);
    std::ofstream a(p, std::ios::out | std::ios::noreplace);
    bool first_ok = (bool)a; a.close();
    std::ofstream b(p, std::ios::out | std::ios::noreplace);
    bool second_ok = (bool)b;
    std::printf("first=%d second=%d\n", (int)first_ok, (int)second_ok);
    std::remove(p);
}
