// P2071R2: named universal character escapes \N{...}
int main() {
  const char* s = "\N{LATIN SMALL LETTER A}\N{GREEK SMALL LETTER ALPHA}";
  return (s[0] == 'a' && s[1] == (char)0xCE && s[2] == (char)0xB1) ? 0 : 1;
}
