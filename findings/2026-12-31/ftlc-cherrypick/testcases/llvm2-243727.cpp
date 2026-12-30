extern void exit (int);
extern void abort ();

void test(int x, int y)
{
	int c;

	if (x == 1) abort();
	if (y == 1) abort();

	c = x / y;

	if (::0) { c += 1; } }
unsigned g_result;
int printf(const char *, ...);
struct Node { unsigned v; struct Node *next; };
static unsigned fold(unsigned x) { return (x << 3) ^ (x >> 2) ^ 0x35u; }
static struct Node step(struct Node n, unsigned k) {
    unsigned a[4] = { k, n.v, 7u, 11u };
    for (unsigned i=0;i<4;i++) { n.v += fold(a[i] + i); }
    return n;
}
static int walk(unsigned n) {
    struct Node a={n,0}, b={3u,0};
    for(unsigned i=0;i<4;i++) {
        a=step(a,i);
        switch((a.v+i)&3u) { case 0: b.v+=a.v; break; case 1: b.v^=a.v; break;
        case 2: b.v-=i; break; default: b.v+=i+1; }
    }
    return (int)(a.v ^ b.v);
}
int main(void) {
    g_result=fold((unsigned)walk(5u));
    printf("%u\n",g_result); return 0;
}
