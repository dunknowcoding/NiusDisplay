/*
 * Self-test for the harness. If these do not pass, no other test result can
 * be trusted.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "nd_test.h"

static nd_recorder rec;

/*
 * Stand-in for a real panel driver: sets a column window then writes pixels.
 * `colstart` is the per-module offset that ST7789 boards get wrong so often
 * (240x240 vs 240x280 vs 135x240), which is exactly what the golden trace is
 * here to pin down.
 */
static void fake_set_window(nd_recorder *r, unsigned x0, unsigned x1,
                            unsigned colstart)
{
    unsigned a = x0 + colstart, b = x1 + colstart;
    nd_rec_push(r, ND_REC_CMD,  0x2A);                     /* CASET */
    nd_rec_push(r, ND_REC_DATA, (unsigned char)(a >> 8));
    nd_rec_push(r, ND_REC_DATA, (unsigned char)(a & 0xFF));
    nd_rec_push(r, ND_REC_DATA, (unsigned char)(b >> 8));
    nd_rec_push(r, ND_REC_DATA, (unsigned char)(b & 0xFF));
}

ND_TEST(rec_records_kind_and_value)
{
    nd_rec_reset(&rec);
    nd_rec_push(&rec, ND_REC_CMD, 0xAF);
    nd_rec_push(&rec, ND_REC_DATA, 0x12);
    nd_rec_push(&rec, ND_REC_DELAY_MS, 120);

    ND_ASSERT_EQ(rec.count, 3);
    ND_ASSERT_EQ(rec.entries[0].kind, ND_REC_CMD);
    ND_ASSERT_EQ(rec.entries[0].value, 0xAF);
    ND_ASSERT_EQ(rec.entries[2].kind, ND_REC_DELAY_MS);
    ND_ASSERT_EQ(rec.entries[2].value, 120);
}

ND_TEST(golden_match_accepts_correct_trace)
{
    char err[256] = {0};
    nd_rec_reset(&rec);
    fake_set_window(&rec, 0, 239, 0);

    /* Comments and line breaks must be tolerated inside golden files. */
    ND_ASSERT_EQ(nd_rec_match(&rec,
        "# CASET, full width, no offset\n"
        "C:2A D:00 D:00\n"
        "D:00 D:EF\n", err, sizeof err), 0);
    if (err[0]) ND_FAIL("unexpected error: %s", err);
}

ND_TEST(golden_match_catches_wrong_offset)
{
    /* The headline bug class: driver applies colstart=20, golden says 0. */
    char err[256] = {0};
    nd_rec_reset(&rec);
    fake_set_window(&rec, 0, 239, 20);

    ND_ASSERT(nd_rec_match(&rec, "C:2A D:00 D:00 D:00 D:EF",
                           err, sizeof err) != 0);
    ND_ASSERT(err[0] != '\0');
}

ND_TEST(golden_match_catches_dc_inversion)
{
    /* Same bytes, wrong D/C line. A byte-only comparison would miss this. */
    char err[256] = {0};
    nd_rec_reset(&rec);
    nd_rec_push(&rec, ND_REC_DATA, 0x2A);      /* should have been a command */

    ND_ASSERT(nd_rec_match(&rec, "C:2A", err, sizeof err) != 0);
}

ND_TEST(golden_match_catches_missing_delay)
{
    /* Dropping a reset delay is silent on a fast MCU and fatal on a slow panel. */
    char err[256] = {0};
    nd_rec_reset(&rec);
    nd_rec_push(&rec, ND_REC_CMD, 0x01);       /* SWRESET, no wait after it */

    ND_ASSERT(nd_rec_match(&rec, "C:01 W:78", err, sizeof err) != 0);
}

ND_TEST(golden_match_catches_extra_trailing_bytes)
{
    char err[256] = {0};
    nd_rec_reset(&rec);
    nd_rec_push(&rec, ND_REC_CMD, 0x2A);
    nd_rec_push(&rec, ND_REC_DATA, 0x00);

    ND_ASSERT(nd_rec_match(&rec, "C:2A", err, sizeof err) != 0);
}

ND_TEST(assert_mem_compares_buffers)
{
    const unsigned char a[4] = { 0xDE, 0xAD, 0xBE, 0xEF };
    const unsigned char b[4] = { 0xDE, 0xAD, 0xBE, 0xEF };
    ND_ASSERT_MEM(a, b, 4);
}

static const nd_test_case CASES[] = {
    ND_CASE(rec_records_kind_and_value),
    ND_CASE(golden_match_accepts_correct_trace),
    ND_CASE(golden_match_catches_wrong_offset),
    ND_CASE(golden_match_catches_dc_inversion),
    ND_CASE(golden_match_catches_missing_delay),
    ND_CASE(golden_match_catches_extra_trailing_bytes),
    ND_CASE(assert_mem_compares_buffers),
};

int main(void)
{
    int fail = nd_test_run("harness", CASES,
                           sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
