#include <fstream>
#include <iostream>
#include <string>

struct MyFileBuf : std::filebuf
{
    // sync() is protected: expose it through a public wrapper
    int do_sync() { return sync(); }
};

int main()
{
    MyFileBuf fb;
    fb.open("sync_demo.txt", std::ios::out | std::ios::trunc);
    std::ostream os(&fb);
    os << "sync flushes this";

    int r = fb.do_sync();                    // flush pending output to the file
    std::cout << "sync() returned " << r << '\n';
    fb.close();

    std::ifstream in("sync_demo.txt");
    std::string s;
    std::getline(in, s);
    std::cout << "file content: " << s << '\n';
}
