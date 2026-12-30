#include <functional>
int sq(int x){return x*x;}
int main(){ std::function_ref<int(int)> r = sq; return r(3) == 9 ? 0 : 1; }
