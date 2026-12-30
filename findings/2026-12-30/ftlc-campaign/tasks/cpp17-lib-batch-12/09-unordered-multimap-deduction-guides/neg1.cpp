// a braced list of bare pairs has no type to deduce the key type from
#include <unordered_map>
int main(){ std::unordered_multimap bad{ {1,2}, {3,4} }; return (int)bad.size(); }
