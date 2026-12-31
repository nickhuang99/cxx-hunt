#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct S {
	char broadcast[32];
	int count;
	char data[] __attribute__((counted_by(count)));
};

struct W {
	int count;
	char tag[4];
	int data[] __attribute__((counted_by(count)));
};

__attribute__((noinline)) void show(struct S *s, struct W *w)
{
	printf("count %d\n", s->count);
	printf("  bdos(s->broadcast, 0) = %zd\n",
	       (ssize_t)__builtin_dynamic_object_size(s->broadcast, 0));
	printf("  bdos(&s->count, 0)    = %zd\n",
	       (ssize_t)__builtin_dynamic_object_size(&s->count, 0));
	printf("  bdos(&s->count, 1)    = %zd\n",
	       (ssize_t)__builtin_dynamic_object_size(&s->count, 1));
	printf("  bdos(s->data, 0)      = %zd\n",
	       (ssize_t)__builtin_dynamic_object_size(s->data, 0));
	printf("  bdos(w->tag, 0)       = %zd\n",
	       (ssize_t)__builtin_dynamic_object_size(w->tag, 0));
}

/* Checked at the call site, as the Linux kernel's FORTIFY_SOURCE does. */
#define checked_memset(p, c, n) \
	__builtin___memset_chk(p, c, n, __builtin_dynamic_object_size(p, 0))

__attribute__((noinline)) void clear(struct S *s)
{
	checked_memset(s->broadcast, 0, sizeof(s->broadcast));
}

int main(int argc, char *argv[])
{
	int count = argc > 1 ? atoi(argv[1]) : -8;
	/* Room for every element the count claims, and none when negative. */
	size_t elems = count > 0 ? count : 0;
	struct S *s = calloc(1, sizeof(*s) + elems * sizeof(s->data[0]));
	struct W *w = calloc(1, sizeof(*w) + elems * sizeof(w->data[0]));

	if (!s || !w)
		return 1;
	s->count = count;
	w->count = count;
	show(s, w);
	clear(s);
	puts("memset of s->broadcast: ok");
	free(s);
	free(w);
	return 0;
}
