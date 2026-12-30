#include <cerrno>
#include <cstdio>
int main() {
    errno = 0;
    int e = errno;
    std::printf("e=%d edom=%d erange=%d perm_nonzero=%d\n", e, EDOM, ERANGE, (int)(EPERM != 0));
    return 0;
}
