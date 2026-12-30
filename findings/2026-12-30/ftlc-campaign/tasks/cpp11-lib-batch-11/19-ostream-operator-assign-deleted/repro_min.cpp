#include <iostream>
#include <sstream>
#include <utility>
int main(){ std::ostringstream s; std::cout = std::move(s); return 0; }
