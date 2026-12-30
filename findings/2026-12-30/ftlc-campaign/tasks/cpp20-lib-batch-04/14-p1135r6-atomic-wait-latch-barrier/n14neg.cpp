#include <latch>
int main(){ std::latch l(0); l.wait(); return 0; }
