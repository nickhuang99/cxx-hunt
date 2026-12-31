#include <cfenv>
#include <cstdio>
int main() {
    std::fenv_t env;
    int r = std::fegetenv(&env);
    printf("%d %d\n", r, (int)(FE_TONEAREST >= 0));
    return 0;
}
