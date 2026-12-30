// I/O library (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io.html
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream os; os << 42 << ':' << 3.5; printf("%s\n", os.str().c_str()); return 0; }
