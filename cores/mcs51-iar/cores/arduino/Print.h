/*
 * Print - the Arduino output base class, for IAR Extended EC++.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Deliberately smaller than Arduino's own. Everything that needs floating
 * point is absent, because on an 8051 a software float library is larger than
 * most complete sketches -- and a print(float) that silently costs 4 KB is a
 * worse outcome than one that does not compile.
 */

#ifndef NIUS_PRINT_H
#define NIUS_PRINT_H

#include <stddef.h>

#define DEC 10
#define HEX 16
#define OCT 8
#define BIN 2

class Print {
public:
    virtual ~Print() { }

    /* The single method a subclass must provide. Everything else is built on
       it, which is what lets one implementation serve a display, a UART and
       anything else. */
    virtual size_t write(unsigned char c) = 0;

    virtual size_t write(const char *s);
    virtual size_t write(const unsigned char *buf, size_t n);

    size_t print(const char *s);
    size_t print(char c);
    size_t print(int v, int base = DEC);
    size_t print(unsigned int v, int base = DEC);
    size_t print(long v, int base = DEC);
    size_t print(unsigned long v, int base = DEC);

    size_t println(void);
    size_t println(const char *s);
    size_t println(char c);
    size_t println(int v, int base = DEC);
    size_t println(long v, int base = DEC);

    virtual void flush(void) { }

private:
    size_t printNumber(unsigned long v, int base);
};

#endif
