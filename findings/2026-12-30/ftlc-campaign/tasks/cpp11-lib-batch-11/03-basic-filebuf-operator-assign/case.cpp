// std::basic_filebuf::operator=(basic_filebuf&&) (C++11) - cppreference example
#include <fstream>
#include <iostream>
#include <string>
#include <cstdio>
#include <utility>
int main() {
    std::ofstream{"ftlc_l11_test.in"} << "test\n";
    std::ifstream fin("ftlc_l11_test.in");
    std::ofstream fout("ftlc_l11_test.out");
    std::string s;
    std::getline(fin, s);
    std::printf("s1=[%s] fin_open=%d fout_open=%d\n", s.c_str(), (int)fin.is_open(), (int)fout.is_open());
    *fin.rdbuf() = std::move(*fout.rdbuf());
    std::printf("after fout_open=%d fin_open=%d\n", (int)fout.is_open(), (int)fin.is_open());
    std::getline(fin, s);
    std::printf("s2=[%s] fail=%d\n", s.c_str(), (int)fin.fail());
    return 0;
}
