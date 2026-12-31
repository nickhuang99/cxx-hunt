// note: cppreference mirror page missing locally; case written from the standard signature
#include <memory>
#include <new>
#include <cstdio>
int main() {
    void* buf = ::operator new(sizeof(int) * 2);
    int* p = static_cast<int*>(buf);
    std::raw_storage_iterator<int*, int> it(p);
    *it = 7;
    ++it;
    *it = 8;
    std::printf("v=%d,%d\n", p[0], p[1]);
    ::operator delete(buf);
    return 0;
}
