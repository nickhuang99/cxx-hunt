#include <mdspan>
int main() { std::aligned_accessor<int, 64> a; (void)a; }
