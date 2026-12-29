enum Color { red [[deprecated("old red")]] = 1, green = 2 };
int main(){ Color c = red; return (int)c - 1; }
