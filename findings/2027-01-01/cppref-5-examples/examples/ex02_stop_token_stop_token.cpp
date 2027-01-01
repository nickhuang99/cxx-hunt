#include <iostream>
#include <stop_token>
#include <utility>

int main()
{
    std::stop_token empty;                     // (1) default-constructed
    std::stop_source src;
    std::stop_token tok = src.get_token();     // token with a stop-state
    std::stop_token copy = tok;                // (2) shares the stop-state
    std::stop_token moved = std::move(tok);    // (3) tok becomes empty

    std::cout << std::boolalpha
              << "empty: stop_possible=" << empty.stop_possible()
              << " stop_requested=" << empty.stop_requested() << '\n'
              << "copy == moved: " << (copy == moved) << '\n'
              << "tok after move: stop_possible=" << tok.stop_possible() << '\n';
}
