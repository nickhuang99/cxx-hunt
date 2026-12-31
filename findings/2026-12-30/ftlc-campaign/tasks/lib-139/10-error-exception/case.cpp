#include <exception>
#include <stdexcept>
#include <cstdio>
#include <string>
int main() {
    try { throw std::runtime_error("boom"); }
    catch (const std::exception& e) { std::printf("caught=%s\n", e.what()); }
    std::printf("what_ok=%d\n", (int)(std::string(std::exception().what()).size() > 0));
    return 0;
}
