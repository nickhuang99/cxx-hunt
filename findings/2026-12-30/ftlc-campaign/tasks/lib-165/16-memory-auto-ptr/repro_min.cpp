#include <memory>
#include <cstdio>
int main() {
    std::auto_ptr<int> p(new int(5));
    std::auto_ptr<int> q(p);
    std::printf("q=%d p_null=%d\n", *q, (int)(p.get() == 0));
    return 0;
}
