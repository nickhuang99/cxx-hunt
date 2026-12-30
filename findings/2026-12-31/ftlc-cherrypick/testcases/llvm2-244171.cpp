int umask(char);

void foo() { umask(0xFFFF); }
