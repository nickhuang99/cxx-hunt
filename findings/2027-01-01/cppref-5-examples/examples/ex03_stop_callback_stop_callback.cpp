#include <iostream>
#include <stop_token>

int main()
{
    std::stop_source src;
    std::stop_token tok = src.get_token();

    {
        std::stop_callback cb(tok, [] { std::cout << "callback on request_stop\n"; });
        std::cout << "requesting stop...\n";
        src.request_stop();                    // invokes cb
    }

    std::stop_source done;
    done.request_stop();
    std::stop_callback late(done.get_token(), [] { std::cout << "already requested\n"; });
    std::cout << "done\n";
}
