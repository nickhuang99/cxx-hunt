int main(){ const char* s="\x{41}"; const char* t="\u{41}"; return (s[0]=='A'&&t[0]=='A')?0:1; }
