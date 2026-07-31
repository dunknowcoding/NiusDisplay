/*
 * NiusDisplay host test harness - implementation.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "nd_test.h"

#include <ctype.h>
#include <stdlib.h>

int nd_test_failures  = 0;
int nd_test_total_fail = 0;
int nd_test_total_run  = 0;

/* ------------------------------------------------------------------ */
/* Assertions                                                          */
/* ------------------------------------------------------------------ */

void nd_test_assert_mem(const char *file, int line, const char *expr,
                        const unsigned char *got, const unsigned char *want,
                        size_t len)
{
    size_t i;
    for (i = 0; i < len; i++) {
        if (got[i] != want[i]) {
            fprintf(stderr,
                    "    FAIL %s:%d: %s differs at byte %lu: got 0x%02X, want 0x%02X\n",
                    file, line, expr, (unsigned long)i, got[i], want[i]);
            nd_test_failures++;
            return;
        }
    }
}

int nd_test_run(const char *suite, const nd_test_case *cases, size_t n)
{
    size_t i;
    int suite_fail = 0;

    printf("== %s ==\n", suite);
    for (i = 0; i < n; i++) {
        nd_test_failures = 0;
        cases[i].fn();
        nd_test_total_run++;
        if (nd_test_failures) {
            suite_fail++;
            nd_test_total_fail++;
            printf("  [FAIL] %s (%d)\n", cases[i].name, nd_test_failures);
        } else {
            printf("  [ ok ] %s\n", cases[i].name);
        }
    }
    printf("%s: %lu run, %d failed\n\n", suite, (unsigned long)n, suite_fail);
    return suite_fail;
}

/* ------------------------------------------------------------------ */
/* Recording bus                                                       */
/* ------------------------------------------------------------------ */

void nd_rec_reset(nd_recorder *r)
{
    r->count = 0;
    r->overflow = 0;
}

void nd_rec_push(nd_recorder *r, nd_rec_kind kind, unsigned char value)
{
    if (r->count >= ND_REC_CAPACITY) {
        r->overflow = 1;   /* keep going; the flag is checked by the matcher */
        return;
    }
    r->entries[r->count].kind  = (unsigned char)kind;
    r->entries[r->count].value = value;
    r->count++;
}

/* Single letter per kind, so traces stay readable and diffable in git. */
static char kind_tag(unsigned char kind)
{
    switch (kind) {
    case ND_REC_CMD:      return 'C';
    case ND_REC_DATA:     return 'D';
    case ND_REC_DELAY_MS: return 'W';
    case ND_REC_RESET:    return 'R';
    case ND_REC_CS:       return 'S';
    default:              return '?';
    }
}

static int tag_kind(char c)
{
    switch (c) {
    case 'C': return ND_REC_CMD;
    case 'D': return ND_REC_DATA;
    case 'W': return ND_REC_DELAY_MS;
    case 'R': return ND_REC_RESET;
    case 'S': return ND_REC_CS;
    default:  return -1;
    }
}

void nd_rec_dump(const nd_recorder *r, FILE *out)
{
    size_t i;
    for (i = 0; i < r->count; i++) {
        /* Wrap at 12 entries so golden files stay reviewable in a diff. */
        fprintf(out, "%c:%02X%s",
                kind_tag(r->entries[i].kind),
                r->entries[i].value,
                ((i % 12) == 11 || i + 1 == r->count) ? "\n" : " ");
    }
    if (r->overflow)
        fprintf(out, "# TRACE OVERFLOW: raise ND_REC_CAPACITY\n");
}

/*
 * Parse the next "X:HH" token, skipping whitespace and '#' comment lines so a
 * golden file can be annotated with what each block of the init sequence does.
 */
static const char *next_token(const char *p, int *kind, unsigned *value)
{
    for (;;) {
        while (*p && isspace((unsigned char)*p)) p++;
        if (*p == '#') {                    /* comment to end of line */
            while (*p && *p != '\n') p++;
            continue;
        }
        break;
    }
    if (!*p) return NULL;

    *kind = tag_kind(*p);
    if (*kind < 0 || p[1] != ':') return NULL;
    p += 2;

    {
        char *end;
        unsigned long v = strtoul(p, &end, 16);
        if (end == p) return NULL;
        *value = (unsigned)v;
        p = end;
    }
    return p;
}

int nd_rec_match(const nd_recorder *r, const char *golden_text,
                 char *err, size_t errlen)
{
    const char *p = golden_text;
    size_t i = 0;

    if (r->overflow) {
        snprintf(err, errlen,
                 "recorder overflowed at %d entries; raise ND_REC_CAPACITY",
                 ND_REC_CAPACITY);
        return -1;
    }

    for (;;) {
        int kind; unsigned value;
        const char *next = next_token(p, &kind, &value);

        if (!next) {                      /* golden exhausted */
            if (i != r->count) {
                snprintf(err, errlen,
                         "trace longer than golden: %lu entries recorded, "
                         "golden has %lu (extra starts %c:%02X)",
                         (unsigned long)r->count, (unsigned long)i,
                         kind_tag(r->entries[i].kind), r->entries[i].value);
                return -1;
            }
            return 0;
        }
        p = next;

        if (i >= r->count) {
            snprintf(err, errlen,
                     "trace shorter than golden: stopped after %lu entries, "
                     "golden expects %c:%02X next",
                     (unsigned long)r->count, kind_tag((unsigned char)kind),
                     value);
            return -1;
        }

        if (r->entries[i].kind != (unsigned char)kind ||
            r->entries[i].value != (unsigned char)value) {
            snprintf(err, errlen,
                     "entry %lu: got %c:%02X, golden %c:%02X",
                     (unsigned long)i,
                     kind_tag(r->entries[i].kind), r->entries[i].value,
                     kind_tag((unsigned char)kind), (unsigned char)value);
            return -1;
        }
        i++;
    }
}

int nd_rec_find(const nd_recorder *r, const char *golden_text,
                char *err, size_t errlen)
{
    nd_rec_entry want[256];
    size_t n = 0, start;
    const char *p = golden_text;

    if (r->overflow) {
        snprintf(err, errlen,
                 "recorder overflowed at %d entries; raise ND_REC_CAPACITY",
                 ND_REC_CAPACITY);
        return -1;
    }

    /* Parse the golden once, so the scan below is a plain memcmp-style walk. */
    for (;;) {
        int kind; unsigned value;
        const char *next = next_token(p, &kind, &value);
        if (!next) break;
        if (n >= sizeof want / sizeof want[0]) {
            snprintf(err, errlen, "golden too long for nd_rec_find (max %lu)",
                     (unsigned long)(sizeof want / sizeof want[0]));
            return -1;
        }
        want[n].kind = (unsigned char)kind;
        want[n].value = (unsigned char)value;
        n++;
        p = next;
    }

    if (n == 0) return 0;               /* an empty golden matches anything */

    if (n > r->count) {
        snprintf(err, errlen,
                 "golden has %lu entries but only %lu were recorded",
                 (unsigned long)n, (unsigned long)r->count);
        return -1;
    }

    for (start = 0; start + n <= r->count; start++) {
        size_t i;
        for (i = 0; i < n; i++)
            if (r->entries[start + i].kind != want[i].kind ||
                r->entries[start + i].value != want[i].value)
                break;
        if (i == n) return 0;
    }

    /*
     * Not found. Report where the first golden entry DOES occur, if anywhere:
     * "the sequence starts here but diverges" is a far more useful message
     * than "absent", and it is usually the actual situation.
     */
    {
        size_t j;
        for (j = 0; j < r->count; j++) {
            if (r->entries[j].kind == want[0].kind &&
                r->entries[j].value == want[0].value) {
                size_t k = 0;
                while (k < n && j + k < r->count &&
                       r->entries[j + k].kind == want[k].kind &&
                       r->entries[j + k].value == want[k].value) k++;
                if (j + k < r->count)
                    snprintf(err, errlen,
                             "golden not found; closest run starts at entry %lu "
                             "and diverges after %lu: got %c:%02X, golden %c:%02X",
                             (unsigned long)j, (unsigned long)k,
                             kind_tag(r->entries[j + k].kind),
                             r->entries[j + k].value,
                             kind_tag(want[k].kind), want[k].value);
                else
                    snprintf(err, errlen,
                             "golden not found; closest run starts at entry %lu "
                             "but the trace ends after %lu of %lu entries",
                             (unsigned long)j, (unsigned long)k,
                             (unsigned long)n);
                return -1;
            }
        }
    }

    snprintf(err, errlen, "golden not found; first entry %c:%02X never appears",
             kind_tag(want[0].kind), want[0].value);
    return -1;
}
