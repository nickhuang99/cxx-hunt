#include <future>
#include <iostream>
#include <type_traits>

int main()
{
    // (1) copy assignment is deleted: packaged_task is move-only
    std::cout << std::boolalpha
              << "packaged_task is copy-assignable: "
              << std::is_copy_assignable_v<std::packaged_task<int()>> << '\n'
              << "packaged_task is move-assignable: "
              << std::is_move_assignable_v<std::packaged_task<int()>> << '\n';

    std::packaged_task<int()> a([] { return 1; });
    std::packaged_task<int()> b;
    b = std::move(a);                               // (2) move assignment

    std::future<int> f = b.get_future();
    b();
    std::cout << "after move assign, b() -> " << f.get() << '\n';
}
