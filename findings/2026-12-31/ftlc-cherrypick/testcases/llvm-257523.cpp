/*abcdef*/
struct T { int a; signed char c[]; };
static struct T h = {
#embed __FILE__ limit(6)
};
int main(void) {
  __builtin_printf("%d: %d %d %d %d %d\n", h.a, h.c[0], h.c[1], h.c[2], h.c[3], h.c[4]);
  return h.c[0] != 42;   /* '/' goes to h.a, then '*','a','b','c','d' into c[] */
}
