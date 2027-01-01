#include <future>
#include <iostream>

int main()
{
    std::promise<int> p;
    std::shared_future<int> sf = p.get_future().share();
    p.set_value(42);

    // get() may be called more than once on a shared_future
    std::cout << "first  get(): " << sf.get() << '\n'
              << "second get(): " << sf.get() << '\n';

    // T& specialization returns a reference to the stored value
    int v = 7;
    std::promise<int&> pr;
    auto fr = pr.get_future().share();
    pr.set_value(v);
    fr.get() = 8;
    std::cout << "v after fr.get() = 8: " << v << '\n';
}
