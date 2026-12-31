#include <system_error>
#include <string>
#include <cstdio>
struct Cat : std::error_category {
  const char* name() const noexcept override { return "cat"; }
  std::string message(int ev) const override { return ev == 1 ? "one" : "other"; }
};
int main(){ Cat c; std::printf("%s %s\n", c.name(), c.message(1).c_str()); return 0; }
