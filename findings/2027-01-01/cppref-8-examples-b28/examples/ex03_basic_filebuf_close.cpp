#include <fstream>
#include <iostream>
#include <string>

int main()
{
    std::filebuf fb;
    fb.open("close_demo.txt", std::ios::out | std::ios::trunc);
    std::ostream os(&fb);
    os << "written before close";

    std::filebuf* r = fb.close();            // flushes and closes; returns this on success
    std::cout << std::boolalpha << "close() ok: " << (r != nullptr) << '\n'
              << "is_open after close: " << fb.is_open() << '\n';

    std::ifstream in("close_demo.txt");
    std::string s;
    std::getline(in, s);
    std::cout << "file content: " << s << '\n';
}
