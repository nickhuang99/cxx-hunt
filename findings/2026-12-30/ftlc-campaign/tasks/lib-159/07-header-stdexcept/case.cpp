#include <stdexcept>
#include <cstdio>
int main(){ try { throw std::runtime_error("e"); } catch (const std::exception& e) { std::printf("%s\n", e.what()); } }
