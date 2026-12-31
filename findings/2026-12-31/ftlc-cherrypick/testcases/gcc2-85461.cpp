/** width is the number of bits occupied by the template parameter v
    */
static const
unsigned int width = (v == 0 ? 0 : bitWidthHolding<(v >> 1)>::width + 1);