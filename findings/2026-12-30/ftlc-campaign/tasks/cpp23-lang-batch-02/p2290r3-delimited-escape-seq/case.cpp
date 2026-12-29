// P2290R3: delimited escape sequences \o{...}, \x{...}, \u{...}
int main() {
  const char* s = "\x{41}\o{101}\u{42}";
  const char* u = "\u{1F600}";
  const char8_t* u8s = u8"\x{43}\u{00e9}";
  return (s[0] == 'A' && s[1] == 'A' && s[2] == 'B' &&
          (unsigned char)u[0] == 0xF0 && (unsigned char)u[1] == 0x9F &&
          u8s[0] == u8'C') ? 0 : 1;
}
