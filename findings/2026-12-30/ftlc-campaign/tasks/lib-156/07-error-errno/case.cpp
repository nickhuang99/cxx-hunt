#include <cerrno>
#include <cstdlib>
#include <cstdio>
int main() {
    errno = 0;
    (void)std::strtol("9999999999999999999999", 0, 10);
    printf("%d %d\n", (int)(errno == ERANGE), (int)(EINVAL > 0));
    return 0;
}
