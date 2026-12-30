#include <chrono>
#include <functional>
int main(){ using namespace std::chrono; std::hash<sys_days>{}(sys_days{year{2026}/12/30}); }
