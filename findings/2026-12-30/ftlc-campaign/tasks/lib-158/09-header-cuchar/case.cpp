#include <cuchar>
#include <cstdio>
int main() {
    char16_t s[4] = u"ab";
    printf("%d %d\n", (int)(s[0] == u'a'), (int)(sizeof(char16_t) == 2));
    return 0;
}
