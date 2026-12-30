// minimal repro
#include <execution>
#include <cstdio>
int main(){ std::execution::scheduler auto* p = nullptr; (void)p; printf("ok\n"); }
