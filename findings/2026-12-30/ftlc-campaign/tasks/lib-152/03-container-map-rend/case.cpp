#include <map>
#include <cstdio>
int main() {
    std::map<int,int> c; c[3]=30; c[1]=10; c[2]=20;
    int n = 0; for (std::map<int,int>::reverse_iterator i = c.rbegin(); i != c.rend(); ++i) ++n;
    std::map<int,int>::const_reverse_iterator cre = c.crend(); --cre;
    printf("rn=%d last=%d\n", n, (int)(cre->first));
    return 0;
}
