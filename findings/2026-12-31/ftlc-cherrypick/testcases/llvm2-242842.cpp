int b[];
extern int b[3];

int main(void) {
    for (unsigned i = 0; i < sizeof b / sizeof b[0]; i++)  /* sizeof b == 12, sizeof b[0] == 4 */
        b[i] = 1;  /* but storage is only created for b[0] */
    return 0;
}
