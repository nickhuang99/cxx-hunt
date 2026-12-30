        #define typeof_typename(T)  typeof(*(typeof(T) *){_Generic(0, T: NULL, default: NULL)})

        // memset_T - memory set type-safe
        #define memset_T(p, val, n, T)   memset_T_(p, val, n, typeof_typename(T))
        #define memset_T_(p, val, n, T)                               \
        (                                                             \
                _Generic(p, T *: (void)0),                            \
                (T *) memsetarray(p, (const T [1]){(val)}, n, sizeof(T))\
        )

        // memsetarray - memory set array
        void *
        memsetarray(void *p, const void *elt, size_t n, size_t size)
        {
                for (size_t i = 0; i < n; i++)
                        memcpy(p + i * size, elt, size);
                return p;
        }
