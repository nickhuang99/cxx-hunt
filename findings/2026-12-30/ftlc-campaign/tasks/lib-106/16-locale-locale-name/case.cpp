#include <locale>
#include <cstdio>
int main(){ std::locale l("C"); printf("[%s]\n", l.name().c_str()); }
