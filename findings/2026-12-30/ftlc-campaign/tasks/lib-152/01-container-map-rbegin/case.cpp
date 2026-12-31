#include <map>
#include <cstdio>
int main() {
    std::map<int,int> c; c[3]=30; c[1]=10; c[2]=20;
    std::map<int,int>::reverse_iterator r = c.rbegin();
    std::map<int,int>::const_reverse_iterator cr = c.crbegin();
    printf("r=%d same=%d nonend=%d\n", (int)(r->first), (int)(cr == c.rbegin()), (int)(c.rend() != c.rbegin()));
    return 0;
}
