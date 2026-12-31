#include <string>
#include <string_view>
int main() {
  std::wstring ws = L"W";
  std::wstring_view wsv = L"V";
  std::wstring r = ws + wsv;
  return (int)r.size();
}
