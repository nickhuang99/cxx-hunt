// P2223R2: Trimming whitespaces before line splicing (C++23)
// Why: before C++23 a backslash separated from the newline by whitespace was
// left alone (GCC warns "backslash and newline separated by space"); C++23
// trims the whitespace so the splice happens.
// This file contains: backslash + 3 spaces + newline; backslash + TAB + newline.
#include <cstdio>

int main() {
    int a = 12\   
34;   // backslash+spaces+NL -> 1234
    int b = 1\	
000;  // backslash+TAB+NL -> 1000
    int c = 5; \	
	c += 6;   // backslash+TAB+NL: statement continues
    std::printf("a=%d b=%d c=%d\n", a, b, c);
    return (a == 1234 && b == 1000 && c == 11) ? 0 : 1;
}
