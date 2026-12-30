// operator<<(duration) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/duration/operator_ltlt.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  std::ostringstream os; os << seconds{42} << "|" << milliseconds{1500} << "|" << duration<double>{1.5} << "|" << hours{2};
  std::cout << os.str() << "\n";
  return 0; }
