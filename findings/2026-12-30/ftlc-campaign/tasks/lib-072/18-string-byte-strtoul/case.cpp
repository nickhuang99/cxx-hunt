#include <cstdlib>
#include <cerrno>
#include <cstdio>
int main() {
    char* end = 0;
    unsigned long a = std::strtoul("  077 tail", &end, 0);
    errno = 0;
    unsigned long b = std::strtoul("99999999999999999999999", 0, 10);
    std::printf("a=%lu rest=%s range=%d b=%lu\n", a, end, (int)(errno == ERANGE), b);
    return 0;
}
