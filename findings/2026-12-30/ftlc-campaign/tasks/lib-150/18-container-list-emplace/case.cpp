#include <list>
#include <cstdio>
int main() {
    std::list<int> l; l.push_back(1); l.push_back(3);
    std::list<int>::iterator it = l.begin(); ++it;
    l.emplace(it, 2);
    int a = 0, b = 0, c = 0; std::list<int>::iterator i = l.begin(); a = *i++;
    b = *i++; c = *i;
    printf("%d %d %d\n", a, b, c);
    return 0;
}
