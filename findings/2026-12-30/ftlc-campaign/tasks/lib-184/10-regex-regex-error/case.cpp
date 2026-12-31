#include <regex>
#include <cstdio>
int main(){
  try { std::regex r("("); std::printf("no_throw\n"); }
  catch (const std::regex_error& e) { std::printf("caught\n"); }
}
