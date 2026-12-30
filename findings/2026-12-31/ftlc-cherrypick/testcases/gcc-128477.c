$ gcc -c t.c
t.c:2:19: error: initialization from pointer to non-enclosed address space
    2 | int __seg_gs *p = &arr[0];
      |                   ^
t.c:2:19: note: expected '__seg_gs int *' but pointer is of type 'int *'