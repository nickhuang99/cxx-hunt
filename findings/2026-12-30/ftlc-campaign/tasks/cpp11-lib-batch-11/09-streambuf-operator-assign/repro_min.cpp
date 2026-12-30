#include <sstream>
int main(){ std::ostringstream s; s.rdbuf()->setg(0,0,0); }
