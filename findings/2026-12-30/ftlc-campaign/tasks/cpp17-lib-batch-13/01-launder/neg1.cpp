// neg1: std::launder takes a pointer argument, never an int
#include <new>
int main(){ return std::launder(1) != nullptr; }
