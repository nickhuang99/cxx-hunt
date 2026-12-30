#include <functional>
int main(){ return (int)std::is_invocable_v<int(*)(int), int, int>; }
