#include <stdlib.h>

static unsigned long next;

int rand(void)
{
    next = next * 1103515245 + 12345;
    return (unsigned int)(next >> 16) & RAND_MAX;
}

void srand(unsigned int seed)
{
    next = seed;
}
