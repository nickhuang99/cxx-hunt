#include <future>
#include <iostream>

int main()
{
    std::packaged_task<int()> empty;                    // no shared state
    std::packaged_task<int()> task([] { return 7; });   // has shared state

    std::cout << std::boolalpha
              << "empty.valid() = " << empty.valid() << '\n'
              << "task.valid()  = " << task.valid() << '\n';
    task();
    std::cout << "after task():   " << task.get_future().get() << '\n';
}
