// Negative probe: emoji are not XID_Start/XID_Continue since P1949R7
int \U0001f550 = 0;           // U+1F550 CLOCK FACE ONE O'CLOCK: ill-formed identifier
int main() { return 0; }
