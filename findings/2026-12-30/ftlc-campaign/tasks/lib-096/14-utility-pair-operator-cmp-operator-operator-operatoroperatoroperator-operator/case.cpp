#include <utility>
#include <cstdio>
int main() {
    std::pair<int,int> a(1,2), b(1,3), c(1,2);
    std::printf("eq=%d ne=%d lt=%d gt=%d le=%d ge=%d\n", (int)(a==c), (int)(a!=b), (int)(a<b), (int)(b>a), (int)(a<=c), (int)(a>=c));
    return 0;
}
