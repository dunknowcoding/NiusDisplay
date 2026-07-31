/*
 * Verifies the octet packing used when CHAR_BIT > 8 (TI C2000).
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The problem this solves: on the host, CHAR_BIT is 8, so ND_OCTET_GET/SET
 * compile to a plain array index and the packed branch never runs. It would
 * ship untested and fail only on real C2000 hardware, which is exactly the
 * situation this project cannot afford.
 *
 * So the packed macros are re-derived here against a deliberately 16-bit
 * storage unit and exercised directly. Keep these definitions character for
 * character in step with nd_types.h.
 */

#include "nd_test.h"

#include <stdio.h>

typedef unsigned short sim_unit;   /* stands in for a 16-bit C2000 char */
typedef unsigned char  sim_u8;

#define SIM_OCTETS_PER_UNIT 2

#define SIM_UNITS_FOR_OCTETS(n) \
    (((n) + SIM_OCTETS_PER_UNIT - 1) / SIM_OCTETS_PER_UNIT)

#define SIM_OCTET_GET(buf, i) \
    ((sim_u8)(((buf)[(i) / SIM_OCTETS_PER_UNIT] >> \
               (8u * ((i) % SIM_OCTETS_PER_UNIT))) & 0xFFu))

#define SIM_OCTET_SET(buf, i, v)                                              \
    ((buf)[(i) / SIM_OCTETS_PER_UNIT] =                                       \
        (sim_unit)(((buf)[(i) / SIM_OCTETS_PER_UNIT] &                        \
                    ~(0xFFu << (8u * ((i) % SIM_OCTETS_PER_UNIT)))) |         \
                   (((unsigned)(v) & 0xFFu) << (8u * ((i) % SIM_OCTETS_PER_UNIT)))))

ND_TEST(units_for_octets_rounds_up)
{
    ND_ASSERT_EQ(SIM_UNITS_FOR_OCTETS(0), 0);
    ND_ASSERT_EQ(SIM_UNITS_FOR_OCTETS(1), 1);   /* a lone octet still needs a unit */
    ND_ASSERT_EQ(SIM_UNITS_FOR_OCTETS(2), 1);
    ND_ASSERT_EQ(SIM_UNITS_FOR_OCTETS(3), 2);
    ND_ASSERT_EQ(SIM_UNITS_FOR_OCTETS(320 * 240 * 2), 76800);
}

ND_TEST(round_trip_preserves_every_octet)
{
    sim_unit buf[SIM_UNITS_FOR_OCTETS(16)];
    int i;
    for (i = 0; i < 16; i++) SIM_OCTET_SET(buf, i, (sim_u8)(i * 17));
    for (i = 0; i < 16; i++) ND_ASSERT_EQ(SIM_OCTET_GET(buf, i), (sim_u8)(i * 17));
}

ND_TEST(low_octet_comes_first)
{
    /* Wire order must be little-octet-first within a unit, so that a C2000
       trace lines up with an AVR trace octet for octet. */
    sim_unit buf[1];
    buf[0] = 0;
    SIM_OCTET_SET(buf, 0, 0xAB);
    SIM_OCTET_SET(buf, 1, 0xCD);
    ND_ASSERT_EQ(buf[0], 0xCDAB);
    ND_ASSERT_EQ(SIM_OCTET_GET(buf, 0), 0xAB);
    ND_ASSERT_EQ(SIM_OCTET_GET(buf, 1), 0xCD);
}

ND_TEST(writing_one_octet_leaves_its_neighbour_alone)
{
    /* The read-modify-write must not clobber the other half of the unit.
       Getting this wrong corrupts every second pixel - visible, but easy to
       misread as a panel timing fault. */
    sim_unit buf[2];
    int i;
    for (i = 0; i < 4; i++) SIM_OCTET_SET(buf, i, 0xFF);

    SIM_OCTET_SET(buf, 1, 0x00);
    ND_ASSERT_EQ(SIM_OCTET_GET(buf, 0), 0xFF);
    ND_ASSERT_EQ(SIM_OCTET_GET(buf, 1), 0x00);
    ND_ASSERT_EQ(SIM_OCTET_GET(buf, 2), 0xFF);

    SIM_OCTET_SET(buf, 2, 0x5A);
    ND_ASSERT_EQ(SIM_OCTET_GET(buf, 1), 0x00);
    ND_ASSERT_EQ(SIM_OCTET_GET(buf, 2), 0x5A);
    ND_ASSERT_EQ(SIM_OCTET_GET(buf, 3), 0xFF);
}

ND_TEST(rgb565_pixel_pair_packs_as_on_the_wire)
{
    /* A red then blue RGB565 pixel, as a panel would receive them. */
    sim_unit buf[SIM_UNITS_FOR_OCTETS(4)];
    const sim_u8 wire[4] = { 0xF8, 0x00, 0x00, 0x1F };
    int i;
    for (i = 0; i < 4; i++) SIM_OCTET_SET(buf, i, wire[i]);
    for (i = 0; i < 4; i++) ND_ASSERT_EQ(SIM_OCTET_GET(buf, i), wire[i]);

    /* Two 16-bit units hold the four octets, and no padding appears. */
    ND_ASSERT_EQ(SIM_UNITS_FOR_OCTETS(4), 2);
    ND_ASSERT_EQ(buf[0], 0x00F8);
    ND_ASSERT_EQ(buf[1], 0x1F00);
}

ND_TEST(odd_length_buffer_has_unused_high_octet)
{
    /* 3 octets in 2 units: the last half-unit is slack and must not be sent. */
    sim_unit buf[SIM_UNITS_FOR_OCTETS(3)];
    ND_ASSERT_EQ(SIM_UNITS_FOR_OCTETS(3), 2);
    buf[0] = buf[1] = 0;
    SIM_OCTET_SET(buf, 0, 0x11);
    SIM_OCTET_SET(buf, 1, 0x22);
    SIM_OCTET_SET(buf, 2, 0x33);
    ND_ASSERT_EQ(SIM_OCTET_GET(buf, 2), 0x33);
    ND_ASSERT_EQ(buf[1] & 0xFF00u, 0);        /* high half untouched */
}

static const nd_test_case CASES[] = {
    ND_CASE(units_for_octets_rounds_up),
    ND_CASE(round_trip_preserves_every_octet),
    ND_CASE(low_octet_comes_first),
    ND_CASE(writing_one_octet_leaves_its_neighbour_alone),
    ND_CASE(rgb565_pixel_pair_packs_as_on_the_wire),
    ND_CASE(odd_length_buffer_has_unused_high_octet),
};

int main(void)
{
    int fail = nd_test_run("octet packing (simulated CHAR_BIT=16)",
                           CASES, sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
