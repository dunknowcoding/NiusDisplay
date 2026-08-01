/*
 * Print implementation.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "Print.h"

size_t Print::write(const char *s)
{
    size_t n = 0;
    if (!s) return 0;
    while (*s) n += write((unsigned char)*s++);
    return n;
}

size_t Print::write(const unsigned char *buf, size_t len)
{
    size_t n = 0;
    while (len--) n += write(*buf++);
    return n;
}

/*
 * Digits are generated least-significant first into a buffer and emitted in
 * reverse, rather than by recursion. An 8051 stack frame is expensive and a
 * 32-bit value in base 2 would recurse 32 deep -- which on a part with 256
 * bytes of internal RAM is a genuine overflow risk, not a style preference.
 */
size_t Print::printNumber(unsigned long v, int base)
{
    char buf[8 * sizeof(unsigned long) + 1];
    int i = 0;
    size_t n = 0;

    if (base < 2) base = 10;

    do {
        unsigned long d = v % (unsigned long)base;
        buf[i++] = (char)(d < 10 ? ('0' + d) : ('A' + d - 10));
        v /= (unsigned long)base;
    } while (v);

    while (i) n += write((unsigned char)buf[--i]);
    return n;
}

size_t Print::print(const char *s)      { return write(s); }
size_t Print::print(char c)             { return write((unsigned char)c); }
size_t Print::print(unsigned int v, int base)  { return printNumber((unsigned long)v, base); }
size_t Print::print(unsigned long v, int base) { return printNumber(v, base); }

size_t Print::print(int v, int base) { return print((long)v, base); }

size_t Print::print(long v, int base)
{
    size_t n = 0;
    /* A minus sign only makes sense in base 10; printing -1 as "-1" in hex
       would be actively misleading, so other bases show the raw pattern. */
    if (base == 10 && v < 0) {
        n += write((unsigned char)'-');
        return n + printNumber((unsigned long)(-v), 10);
    }
    return printNumber((unsigned long)v, base);
}

size_t Print::println(void)             { return write("\r\n"); }
size_t Print::println(const char *s)    { return print(s) + println(); }
size_t Print::println(char c)           { return print(c) + println(); }
size_t Print::println(int v, int base)  { return print(v, base) + println(); }
size_t Print::println(long v, int base) { return print(v, base) + println(); }
