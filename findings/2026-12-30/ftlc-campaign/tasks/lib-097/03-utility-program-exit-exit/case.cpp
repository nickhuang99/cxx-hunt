#include <cstdlib>
#include <cstdio>
int main() {
    std::printf("calling_exit\n");
    std::fflush(stdout);
    std::exit(3);
    return 0;
}
