#include <regex>
#include <cstdio>
int main(){
  std::regex_error e(std::regex_constants::error_badbrace);
  std::printf("code_eq=%d what_nonempty=%d\n", (int)(e.code() == std::regex_constants::error_badbrace),
              (int)(std::string(e.what()).size() > 0));
}
