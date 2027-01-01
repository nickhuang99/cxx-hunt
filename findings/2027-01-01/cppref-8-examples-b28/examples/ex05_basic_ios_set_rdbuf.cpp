#include <iostream>
#include <sstream>
#include <string>

// set_rdbuf is protected: a derived class can call it to attach a buffer
struct MyStream : std::istream
{
    MyStream() : std::istream(nullptr) {}
    void attach(std::streambuf* sb) { set_rdbuf(sb); }   // does not clear the state
};

int main()
{
    std::istringstream src("hello");
    MyStream ms;
    ms.attach(src.rdbuf());
    std::string word;
    ms >> word;
    std::cout << "read: " << word << '\n'
              << "good: " << ms.good() << '\n';
}
