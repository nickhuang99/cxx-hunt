#include <random>
int main(){ std::subtract_with_carry_engine<unsigned, 24, 10, 5> e; return e() == 0; }
