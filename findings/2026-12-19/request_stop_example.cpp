// cppreference / w/cpp/thread/stop_source/request_stop — Example (draft, cxx-hunt agent)
// Design purpose: request_stop() asks all stop_tokens from the same stop_source to stop.
#include <iostream>
#include <stop_token>
#include <thread>

int main()
{
    std::stop_source s;
    std::stop_token tok = s.get_token();
    std::cout << std::boolalpha;
    std::cout << "stop_requested before: " << tok.stop_requested() << '\n';   // false
    bool called = s.request_stop();
    std::cout << "request_stop returned: " << called << '\n';                 // true
    std::cout << "stop_requested after: " << tok.stop_requested() << '\n';    // true
    std::cout << "second request_stop returned: " << s.request_stop() << '\n';// false
}
