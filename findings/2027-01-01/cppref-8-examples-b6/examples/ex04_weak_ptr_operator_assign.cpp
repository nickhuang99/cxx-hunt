#include <iostream>
#include <memory>
#include <string>

int main()
{
    auto sp = std::make_shared<std::string>("hello");
    std::weak_ptr<std::string> w1 = sp;          // from shared_ptr
    std::weak_ptr<std::string> w2;
    w2 = w1;                                     // (1) copy assignment
    std::weak_ptr<std::string> w3;
    w3 = std::move(w2);                          // (4) move assignment

    std::cout << "w1 use_count: " << w1.use_count() << '\n'
              << "w2 expired after move: " << std::boolalpha << w2.expired() << '\n'
              << "w3 lock: " << (w3.lock() ? *w3.lock() : std::string("(empty)")) << '\n';

    w1 = std::weak_ptr<std::string>{};           // assign an empty weak_ptr: releases the object
    std::cout << "w1 expired after reset: " << w1.expired() << '\n';
}
