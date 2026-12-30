#include <string_view>
#include <cstdio>
int main(){ using namespace std::literals;
  std::string_view sv = "https://cppreference.com";
  printf("%d %d %d %d %d %d %d\n",
    (int)sv.ends_with(".com"sv), (int)sv.ends_with(".org"sv),
    (int)std::string_view("C++20").ends_with('0'), (int)std::string_view("C++20").ends_with('3'),
    (int)std::string_view("string_view").ends_with("view"), (int)std::string_view("string_view").ends_with("View"),
    (int)std::string_view().ends_with("")); }
