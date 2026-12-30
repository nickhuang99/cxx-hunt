// braced list of bare pairs: no type to deduce from (cppreference: "Error: braced-init-list has no type")
#include <map>
#include <string>
int main(){ std::map bad = {{"a", 1}}; return (int)bad.size(); }
