// std::launder on void* is ill-formed ([ptr.launder]/1 requires !is_void_v<T>); known #1552
#include <new>
int main(){ void* p = nullptr; (void)std::launder(p); return 0; }
