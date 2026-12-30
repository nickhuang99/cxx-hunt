// duration from_stream — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/duration/from_stream.html
#include <chrono>
#include <sstream>
#include <iostream>
int main(){ using namespace std::chrono;
  minutes mm{}; std::istringstream is("42"); from_stream(is, "%M", mm);
  seconds ss{}; std::istringstream is2("7.5"); from_stream(is2, "%S", ss);
  std::cout << mm.count() << "|" << ss.count() << "\n";
  return 0; }
