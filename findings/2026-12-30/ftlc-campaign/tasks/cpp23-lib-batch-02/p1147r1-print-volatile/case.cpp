// P1147R1: Printing volatile T* (operator<< for volatile T* / volatile void*)
#include <iostream>
#include <sstream>
#include <cstdio>
#include <string>

int main() {
    int x = 7;
    volatile int* vp = &x;
    volatile void* vv = vp;
    std::ostringstream os;
    os << vp << ' ' << vv;
    std::string s = os.str();
    std::printf("hexish=%d two=%d deref=%d\n",
                (int)(s.rfind("0x", 0) == 0),
                (int)(s.find(' ') != std::string::npos), *vp);
    return 0;
}
