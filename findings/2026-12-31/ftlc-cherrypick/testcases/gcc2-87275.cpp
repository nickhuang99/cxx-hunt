int x = 0, y = 0;
int& r = b ? x : y;
return (x++) + (r++);