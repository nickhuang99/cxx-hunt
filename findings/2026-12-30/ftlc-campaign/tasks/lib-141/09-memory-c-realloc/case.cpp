#include <cstdlib>
#include <cstring>
#include <cstdio>
int main() {
    int* p = (int*)std::malloc(2 * sizeof(int));
    p[0] = 1; p[1] = 2;
    p = (int*)std::realloc(p, 4 * sizeof(int));
    p[2] = 3;
    std::printf("%d %d %d\n", p[0], p[1], p[2]);
    std::free(p);
    return 0;
}
