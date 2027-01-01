#include <coroutine>
#include <iostream>

int main()
{
    // a default-constructed handle does not refer to a coroutine
    std::coroutine_handle<> h{};
    std::cout << std::boolalpha
              << "default handle == nullptr: " << (h == nullptr) << '\n'
              << "default handle.done(): " << h.done() << '\n';

    std::coroutine_handle<> t = std::noop_coroutine();
    std::cout << "noop_coroutine() != nullptr: " << (t != nullptr) << '\n'
              << "noop_coroutine().done(): " << t.done() << '\n'
              << "hash(noop) == hash(noop): "
              << (std::hash<std::coroutine_handle<>>{}(t) ==
                  std::hash<std::coroutine_handle<>>{}(t)) << '\n';
    std::cout << "same address -> equal: "
              << (std::coroutine_handle<>::from_address(t.address()) == t) << '\n';
}
