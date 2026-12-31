#include <cfenv>
#include <cstdio>
int main() {
    std::fenv_t env;
    int r = std::fegetenv(&env);
    int s = std::fesetenv(FE_DFL_ENV);
    std::printf("get=%d set_dfl=%d ok=%d\n", r, s, (int)(FE_DFL_ENV != 0));
    return 0;
}
