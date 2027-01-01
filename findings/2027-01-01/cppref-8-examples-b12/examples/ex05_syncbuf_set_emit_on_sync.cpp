#include <iostream>
#include <sstream>
#include <syncstream>

int main()
{
    std::stringbuf target;
    std::syncbuf out(&target);
    out.sputn("data", 4);

    // default policy is false: a flush (pubsync) does NOT emit yet
    out.pubsync();
    std::cout << "emit_on_sync=false, after pubsync: target='" << target.str() << "'\n";

    out.set_emit_on_sync(true);            // flushes now apply immediately
    out.pubsync();
    std::cout << "emit_on_sync=true,  after pubsync: target='" << target.str() << "'\n";
}
