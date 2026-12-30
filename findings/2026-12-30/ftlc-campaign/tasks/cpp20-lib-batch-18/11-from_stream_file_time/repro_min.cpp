// minimal repro: from_stream for file_time missing in ftlc (rejects-valid)
#include <chrono>
#include <sstream>
int main() {
  std::chrono::file_time<std::chrono::seconds> t;
  std::istringstream is("2024-03-05 12:00:00");
  std::chrono::from_stream(is, "%F %T", t);
  return is.fail() ? 1 : 0;
}
