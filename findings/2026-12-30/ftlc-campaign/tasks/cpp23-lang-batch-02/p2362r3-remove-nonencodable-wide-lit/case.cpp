// P2362R3: remove non-encodable wide character literals and multicharacter wide
// character literals. Valid wide literals with one encodable character remain valid.
int main() {
  wchar_t a = L'a';
  wchar_t b = L'\u00e9';
  wchar_t c = L'é';
  return (a == 97 && b == 0xe9 && c == 0xe9) ? 0 : 1;
}
