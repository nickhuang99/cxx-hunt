#include <memory>
int main() { int x = 1; int* p = std::assume_aligned<3>(&x); return *p; }
