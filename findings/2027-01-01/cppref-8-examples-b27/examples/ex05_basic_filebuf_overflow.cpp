#include <fstream>
#include <iostream>
#include <string>

int main()
{
    std::filebuf fb;
    fb.open("overflow_demo.txt", std::ios::out | std::ios::trunc);
    std::ostream os(&fb);
    os << "hello overflow";               // characters accumulate, overflow() flushes them
    os.flush();
    fb.close();

    std::ifstream in("overflow_demo.txt");
    std::string s;
    std::getline(in, s);
    std::cout << "file content: " << s << '\n';
}
