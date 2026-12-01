#include "defs.h"

extern int asm_add(int x, int y);

int compute_b(int x, int y)
{
    return asm_add(x, y) * SCALE_FACTOR;
}
