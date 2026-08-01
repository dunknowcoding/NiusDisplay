/*
 * NiusDisplay host test harness.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Deliberately tiny and dependency-free: it must build with the same plain
 * C99 the portable core targets, so the harness itself never becomes the
 * reason a test cannot run somewhere.
 *
 * Two kinds of assertion matter here, and they check different things:
 *
 *   ND_ASSERT_*      - ordinary value checks.
 *   ND_ASSERT_TRACE  - compares the bytes a driver actually emitted against a
 *                      committed golden trace derived from the datasheet.
 *
 * The second is the important one. A driver and its expected byte stream are
 * two independent readings of the same datasheet, so a mismatch means one of
 * them is wrong. That is real verification rather than a driver agreeing with
 * itself, and it works with no display hardware attached.
 */

#ifndef ND_TEST_H
#define ND_TEST_H

#include <stddef.h>
#include <stdio.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* Runner                                                              */
/* ------------------------------------------------------------------ */

typedef void (*nd_test_fn)(void);

typedef struct {
    const char *name;
    nd_test_fn  fn;
} nd_test_case;

extern int nd_test_failures;   /* failures in the case currently running */
extern int nd_test_total_fail;
extern int nd_test_total_run;

#define ND_TEST(name) static void name(void)
#define ND_CASE(fn)   { #fn, fn }

#define ND_FAIL(fmt, ...)                                                     \
    do {                                                                      \
        fprintf(stderr, "    FAIL %s:%d: " fmt "\n",                          \
                __FILE__, __LINE__, ##__VA_ARGS__);                           \
        nd_test_failures++;                                                   \
    } while (0)

#define ND_ASSERT(cond)                                                       \
    do { if (!(cond)) ND_FAIL("assertion failed: %s", #cond); } while (0)

/* Spelled-out forms. Worth having: at a call site "assert true that this is
   lit" reads as an intent, where a bare ND_ASSERT of the same expression
   reads as a condition and is easier to misread when negated. */
#define ND_ASSERT_TRUE(cond)                                                  \
    do { if (!(cond)) ND_FAIL("expected true: %s", #cond); } while (0)

#define ND_ASSERT_FALSE(cond)                                                 \
    do { if (cond) ND_FAIL("expected false: %s", #cond); } while (0)

#define ND_ASSERT_EQ(got, want)                                               \
    do {                                                                      \
        long _g = (long)(got), _w = (long)(want);                             \
        if (_g != _w)                                                         \
            ND_FAIL("%s: got %ld, want %ld", #got, _g, _w);                   \
    } while (0)

#define ND_ASSERT_STR(got, want)                                              \
    do {                                                                      \
        const char *_g = (got), *_w = (want);                                 \
        if (strcmp(_g, _w) != 0)                                              \
            ND_FAIL("%s: got \"%s\", want \"%s\"", #got, _g, _w);             \
    } while (0)

/* Byte-for-byte comparison with a readable diff at the first mismatch. */
#define ND_ASSERT_MEM(got, want, len)                                         \
    nd_test_assert_mem(__FILE__, __LINE__, #got,                              \
                       (const unsigned char *)(got),                          \
                       (const unsigned char *)(want), (size_t)(len))

void nd_test_assert_mem(const char *file, int line, const char *expr,
                        const unsigned char *got, const unsigned char *want,
                        size_t len);

int nd_test_run(const char *suite, const nd_test_case *cases, size_t n);

/* ------------------------------------------------------------------ */
/* Recording bus                                                       */
/* ------------------------------------------------------------------ */
/*
 * Captures everything a driver pushes at the wire, tagged so that a golden
 * trace can distinguish a command byte from its data. Without the tag a
 * trace cannot catch a driver that sends the right bytes with D/C inverted,
 * which is a real and easy mistake.
 */

typedef enum {
    ND_REC_CMD = 0,   /* D/C low  */
    ND_REC_DATA,      /* D/C high */
    ND_REC_DELAY_MS,  /* value = milliseconds requested */
    ND_REC_RESET,     /* value = new reset pin level    */
    ND_REC_CS,        /* value = new chip-select level  */

    /*
     * A raw GPIO transition on a pin the stub does not otherwise interpret,
     * encoded as (pin << 1) | level. Needed for bit-banged protocols such as
     * the TM1637's, which uses no peripheral at all -- without this there is
     * nothing to compare against a datasheet.
     */
    ND_REC_GPIO
} nd_rec_kind;

typedef struct {
    unsigned char kind;
    unsigned char value;
} nd_rec_entry;

#ifndef ND_REC_CAPACITY
#define ND_REC_CAPACITY 8192
#endif

typedef struct {
    nd_rec_entry entries[ND_REC_CAPACITY];
    size_t       count;
    int          overflow;   /* set once capacity is exceeded */
} nd_recorder;

void nd_rec_reset(nd_recorder *r);
void nd_rec_push(nd_recorder *r, nd_rec_kind kind, unsigned char value);

/* Dump as "C:AF D:00 D:01 W:120" — the form used in golden trace files. */
void nd_rec_dump(const nd_recorder *r, FILE *out);

/*
 * Compare against a golden trace written in that same text form. Returns 0 on
 * match. On mismatch it reports the entry index and both decoded values, so a
 * wrong offset or a missing delay is immediately readable.
 */
int nd_rec_match(const nd_recorder *r, const char *golden_text,
                 char *err, size_t errlen);

/*
 * Like nd_rec_match, but succeeds if the golden appears as a contiguous run
 * ANYWHERE in the trace rather than being the whole of it.
 *
 * This is what init sequences need. Pinning a driver's entire opening would
 * lock down the gamma table too, so every future tuning change would fail the
 * test without catching more real bugs. Finding a run lets a test assert the
 * part that matters -- reset, sleep-out, pixel format, the window offset --
 * while leaving the rest free to evolve.
 */
int nd_rec_find(const nd_recorder *r, const char *golden_text,
                char *err, size_t errlen);

#endif /* ND_TEST_H */
