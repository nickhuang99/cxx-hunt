#include <future>
#include <iostream>
#include <string>
#include <thread>

int main()
{
    std::promise<std::string> p;
    std::future<std::string> f = p.get_future();
    std::shared_future<std::string> sf = f.share();   // move ctor from future
    std::shared_future<std::string> sf2 = sf;         // copyable: shares the same state

    p.set_value("hello");

    std::thread t1([sf] { std::cout << "t1: " << sf.get() << '\n'; });
    std::thread t2([sf2] { std::cout << "t2: " << sf2.get() << '\n'; });
    t1.join();
    t2.join();

    std::shared_future<int> d;                        // default: valid() == false
    std::cout << std::boolalpha << "default shared_future valid = " << d.valid() << '\n';
}
