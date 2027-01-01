#include <iostream>
#include <sstream>
#include <syncstream>

int main()
{
    std::stringbuf target;
    {
        std::syncbuf out(&target);
        out.sputn("pending", 7);
        std::cout << "inside scope: target='" << target.str() << "'\n";
    }   // ~basic_syncbuf calls emit(): pending output reaches target
    std::cout << "after scope:  target='" << target.str() << "'\n";
}
