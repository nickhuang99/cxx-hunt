#include <exception>
#include <cstdio>
void myterm() { }
int main() {
    std::terminate_handler old = std::set_terminate(myterm);
    std::terminate_handler cur = std::get_terminate();
    std::set_terminate(old);
    printf("cur=%d restored=%d\n", (int)(cur == myterm), (int)(std::get_terminate() == old));
    return 0;
}
