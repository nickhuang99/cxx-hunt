#include <regex>
#include <cstdio>
int main() {
    std::regex_traits<char> t;
    const char* s = "abc";
    int len = (int)t.length(s, s + 3);
    char tr = t.translate('a');
    bool eq = t.isctype('a', t.lookup_classname("alpha", "alpha" + 5));
    std::printf("len=%d tr=%c alpha=%d\n", len, tr, (int)eq);
    return 0;
}
