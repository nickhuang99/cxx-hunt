// cppreference / w/cpp/thread/barrier/arrive_and_wait — Example (draft, cxx-hunt agent)
// Design purpose: a barrier blocks until a fixed number of threads arrive; then all proceed.
#include <barrier>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

std::barrier stage(2);

void worker(std::string name)
{
    std::cout << name << " finished phase 1\n";
    stage.arrive_and_wait();          // blocks until the other thread arrives too
    std::cout << name << " starts phase 2\n";
}

int main()
{
    std::thread t1(worker, "A"), t2(worker, "B");
    t1.join();
    t2.join();
}
