#include <initializer_list>
#include <cstdio>
int main() {
    std::initializer_list<int> l = {1, 2, 3};
    int s = 0; for (const int* p = l.begin(); p != l.end(); ++p) s += *p;
    printf("%d\n", s);
    return 0;
}
