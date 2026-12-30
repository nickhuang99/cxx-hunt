#include <fstream>
int main() { std::filebuf a, b; a = b; return 0; }  // must be rejected: deleted copy assignment
