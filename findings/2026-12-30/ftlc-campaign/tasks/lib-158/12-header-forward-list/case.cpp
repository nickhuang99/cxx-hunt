#include <forward_list>
#include <cstdio>
int main() {
    std::forward_list<int> f; f.push_front(1); f.push_front(2); f.push_front(3);
    int n = 0; for (std::forward_list<int>::iterator i = f.begin(); i != f.end(); ++i) ++n;
    printf("%d %d\n", n, f.front());
    return 0;
}
