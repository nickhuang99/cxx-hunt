// map<int,string>::merge(multimap<int,string>&) IS valid (cppreference merge (3)): both accept
#include <map>
#include <string>
#include <cstdio>
int main(){ std::map<int,std::string> a{{1,"a"},{2,"two"}}; std::multimap<int,std::string> mm{{2,"dup"},{4,"four"},{4,"four2"}}; a.merge(mm); printf("a=%zu mm=%zu a4=%s\n", a.size(), mm.size(), a[4].c_str()); return 0; }
