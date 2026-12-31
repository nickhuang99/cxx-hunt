#include <map>
#include <cstdio>
int main() {
    std::map<int,int> c; c[3]=30; c[1]=10; c[2]=20;
    std::map<int,int>::iterator it = c.begin();
    std::map<int,int>::const_iterator ci = c.cbegin();
    printf("nonempty=%d cbegin_eq=%d v=%d\n", (int)(it != c.end()), (int)(ci == c.cbegin()), (int)(it->first));
    return 0;
}
