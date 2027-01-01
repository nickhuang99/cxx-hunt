#include <future>
#include <iostream>

int main()
{
    std::packaged_task<int()> task1([] { return 1; });
    std::packaged_task<int()> task2([] { return 2; });

    std::future<int> f1 = task1.get_future();
    std::future<int> f2 = task2.get_future();

    task1.swap(task2);   // exchange shared states and stored tasks

    task1();             // now runs the lambda returning 2
    task2();             // now runs the lambda returning 1
    std::cout << "f1 = " << f1.get() << ", f2 = " << f2.get() << '\n';
}
