#include <string>
#include <string_view>
int main() {
  std::wstring ws = L"W";
  std::wstring_view wsv = L"V";
  std::wstring r = ws + wsv;   // P2591R5: operator+(basic_string<C,T,A>, basic_string_view<C,T>)
  return (int)r.size();
}
