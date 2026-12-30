using T = unsigned char [[gnu::vector_size(16)]];
static_assert(sizeof(T) == 16);
