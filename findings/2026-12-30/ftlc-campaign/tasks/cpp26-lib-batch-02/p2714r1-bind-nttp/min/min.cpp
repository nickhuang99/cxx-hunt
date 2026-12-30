#include <functional>
int add(int a, int b){ return a+b; }
int main(){ auto f = std::bind_front<&add>(10); return f(5)==15 ? 0 : 1; }
