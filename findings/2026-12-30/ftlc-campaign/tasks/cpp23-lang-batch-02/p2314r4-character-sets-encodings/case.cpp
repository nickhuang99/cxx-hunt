// P2314R4: character sets and encodings — renamed basic character set / translation
// character set (C++23); UCN identifiers and UTF-8 source text are translation-set members.
int café = 1;        // UCN / UTF-8 identifier (Annex E allowed characters)
int π = 3;
const char* s = "utf8: \u00e9 \U0001F600";
const char8_t* u = u8"abc\u00e9";
int main() {
  char c = '\u0041';
  int count = 0;
  for (const char* p = s; *p != 0; ++p) ++count;
  int ok = (café + π == 4) && (c == 'A') && (u[0] == u8'a') && count > 0;
  return ok ? 0 : 1;
}
