#include <exec/task.hpp>
#include <iostream>
#include <string>
#include <vector>

auto vector_of_strings() -> stdexec::task<std::vector<std::string>>;

auto example_task() -> stdexec::task<>
{
    for (auto& str : co_await vector_of_strings())
    {
        std::cout << str << std::endl;
    }
    co_return;
}
