#include <sys/types.h>
#include <ctype.h>
#include <libapi.h>
#include <stdio.h>
#include "c2_int.h"

#define PUTCHAR_BUF_SIZE 32

static int column = 0;
static int count = 0;
static char buf[PUTCHAR_BUF_SIZE];

inline void _putchar(ch)
    char ch;
{
    switch (ch) {
    case '\n':
        _putchar('\r');
        column = 0;
        break;
    case '\t':
        do {
            _putchar(' ');
        } while (column & 7);
        return;
    default:
        if (isprint((unsigned char)ch)) {
            column++;
        }
        break;
    }
    if (count >= PUTCHAR_BUF_SIZE) {
        write(1, buf, count);
        count = 0;
    }
    buf[count++] = ch;
}

inline void _putchar_flash(void)
{
    if (count > 0) {
        write(1, buf, count);
        count = 0;
    }
}

void putchar(char ch)
{
    _putchar(ch);
    _putchar_flash();
}
