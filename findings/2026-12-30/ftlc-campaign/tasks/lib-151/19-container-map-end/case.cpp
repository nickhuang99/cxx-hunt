#include <map>
#include <cstdio>
int main() {
    std::map<int,int> c; c[3]=30; c[1]=10; c[2]=20;
    std::map<int,int>::iterator e = c.end();
    std::map<int,int>::const_iterator ce = c.cend();
    int n = 0; for (std::map<int,int>::iterator i = c.begin(); i != e; ++i) ++n;
    --e;
    printf("n=%d last=%d ceq=%d\n", n, (int)(e->first), (int)(ce == c.cend()));
    return 0;
}
