#include <cerrno>
#include <cstdio>
int main() {
    errno = 0;
    printf("%d %d\n", (int)(EINVAL > 0), (int)(errno == 0));
    return 0;
}
