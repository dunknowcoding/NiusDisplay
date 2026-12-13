/*
 * Module database: the entries, and the invariants that keep it trustworthy.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * The database is the library's headline claim, so these tests are less about
 * code paths than about the data being right and staying right. A silently
 * wrong offset here produces a shifted image that the user cannot debug,
 * because the library is telling them it knows the module.
 */

#include "nd_test.h"
#include "nd_modules.h"

#include <stdio.h>
#include <string.h>

/* =====================================================================
 * Structural invariants
 * ===================================================================== */

ND_TEST(every_id_has_an_entry)
{
    /*
     * The table is indexed by enum, so a missing or extra row silently shifts
     * every entry after it -- turning a 1.14" module into a 1.9" one. Walking
     * the whole enum is the only way to catch that.
     */
    nd_module_id id;
    for (id = (nd_module_id)(ND_MODULE_UNKNOWN + 1); id < ND_MODULE_COUNT;
         id = (nd_module_id)(id + 1)) {
        nd_panel_cfg cfg;
        memset(&cfg, 0, sizeof cfg);
        ND_ASSERT_EQ(nd_module_config(id, &cfg), ND_OK);
        ND_ASSERT_TRUE(cfg.width > 0);
        ND_ASSERT_TRUE(cfg.height > 0);
        ND_ASSERT_TRUE(nd_module_controller(id) != ND_CTRL_NONE);
    }
}

ND_TEST(the_visible_window_always_fits_inside_controller_memory)
{
    /*
     * width + col_start must not exceed mem_width, or the driver addresses
     * memory the controller does not have and the panel ignores the write.
     * This is the invariant most easily broken by adding an entry with a
     * copy-pasted memory size.
     */
    nd_module_id id;
    for (id = (nd_module_id)(ND_MODULE_UNKNOWN + 1); id < ND_MODULE_COUNT;
         id = (nd_module_id)(id + 1)) {
        nd_panel_cfg c;
        nd_module_config(id, &c);
        if (c.width + c.col_start > c.mem_width)
            ND_FAIL("module %d: width %d + col_start %d exceeds mem_width %d",
                    (int)id, (int)c.width, (int)c.col_start, (int)c.mem_width);
        if (c.height + c.row_start > c.mem_height)
            ND_FAIL("module %d: height %d + row_start %d exceeds mem_height %d",
                    (int)id, (int)c.height, (int)c.row_start, (int)c.mem_height);
    }
}

ND_TEST(unknown_ids_are_rejected_rather_than_defaulted)
{
    /*
     * Substituting a default for an unknown module would draw a shifted or
     * mirrored image, which is far harder to diagnose than a clean failure.
     */
    nd_panel_cfg cfg;
    ND_ASSERT_EQ(nd_module_config(ND_MODULE_UNKNOWN, &cfg), ND_ERR_PARAM);
    ND_ASSERT_EQ(nd_module_config(ND_MODULE_COUNT, &cfg), ND_ERR_PARAM);
    ND_ASSERT_EQ(nd_module_config((nd_module_id)999, &cfg), ND_ERR_PARAM);
    ND_ASSERT_EQ(nd_module_config(ND_MOD_ST7789_240X240_1IN3, 0), ND_ERR_PARAM);
    ND_ASSERT_EQ(nd_module_controller(ND_MODULE_UNKNOWN), ND_CTRL_NONE);
}

/* =====================================================================
 * The entries that exist because a real module got it wrong
 * ===================================================================== */

ND_TEST(st7789_variants_share_memory_but_differ_in_window)
{
    nd_panel_cfg a, b, c;
    nd_module_config(ND_MOD_ST7789_240X280_1IN69, &a);
    nd_module_config(ND_MOD_ST7789_135X240_1IN14, &b);
    nd_module_config(ND_MOD_ST7789_170X320_1IN9,  &c);

    /* Same controller memory in all three. */
    ND_ASSERT_EQ(a.mem_width, 240);  ND_ASSERT_EQ(a.mem_height, 320);
    ND_ASSERT_EQ(b.mem_width, 240);  ND_ASSERT_EQ(b.mem_height, 320);
    ND_ASSERT_EQ(c.mem_width, 240);  ND_ASSERT_EQ(c.mem_height, 320);

    /* Different windows: this is the whole reason the database exists. */
    ND_ASSERT_EQ(a.row_start, 20);   /* 1.69": the most reported ST7789 fault */
    ND_ASSERT_EQ(b.col_start, 52);
    ND_ASSERT_EQ(b.row_start, 40);
    ND_ASSERT_EQ(c.col_start, 35);
}

ND_TEST(waveshare_147_rotated_window)
{
    nd_panel panel;
    nd_u8 r;
    nd_coord col, row;
    memset(&panel, 0, sizeof panel);
    ND_ASSERT_EQ(nd_module_controller(ND_MOD_WAVESHARE_1IN47), ND_CTRL_ST7789);
    ND_ASSERT_EQ(nd_module_config(ND_MOD_WAVESHARE_1IN47, &panel.cfg), ND_OK);
    ND_ASSERT_EQ(panel.cfg.width, 172);
    ND_ASSERT_EQ(panel.cfg.height, 320);
    for (r = 0; r < 4; ++r) {
        panel.rotation = r;
        nd_panel_offsets(&panel, &col, &row);
        ND_ASSERT_EQ(col, (r & 1) ? 0 : 34);
        ND_ASSERT_EQ(row, (r & 1) ? 34 : 0);
    }
}

ND_TEST(waveshare_183_rev2_portrait_origin)
{
    nd_panel_cfg cfg;
    ND_ASSERT_EQ(nd_module_config(ND_MOD_WAVESHARE_1IN83_REV2, &cfg), ND_OK);
    ND_ASSERT_EQ(cfg.width, 240);
    ND_ASSERT_EQ(cfg.height, 284);
    ND_ASSERT_EQ(cfg.row_start, 0);
    ND_ASSERT_EQ(cfg.col_start, 0);
    ND_ASSERT_EQ(nd_module_controller(ND_MOD_WAVESHARE_1IN83_REV2), ND_CTRL_ST7789);
}

ND_TEST(st7735_tabs_are_distinct_entries)
{
    /*
     * Red and green tab differ only in offsets, and nothing on the board says
     * which you have except the colour of the film. One driver setting cannot
     * cover both, so they are separate entries.
     */
    nd_panel_cfg green, red;
    nd_module_config(ND_MOD_ST7735_128X160_GREENTAB, &green);
    nd_module_config(ND_MOD_ST7735_128X160_REDTAB, &red);

    ND_ASSERT_EQ(green.col_start, 2);
    ND_ASSERT_EQ(green.row_start, 1);
    ND_ASSERT_EQ(red.col_start, 0);
    ND_ASSERT_EQ(red.row_start, 0);

    /* ST7735 memory is 132x162, NOT the 240x320 of an ST7789. */
    ND_ASSERT_EQ(green.mem_width, 132);
    ND_ASSERT_EQ(green.mem_height, 162);
}

ND_TEST(sh1106_is_not_an_ssd1306)
{
    /*
     * The defining case for this whole database. An SH1106 is sold as an
     * SSD1306 and looks identical, but has 132 columns of memory behind a
     * 128 px window. Driven as an SSD1306 it shows a two-pixel offset with
     * noise down one edge. col_start = 2 is the entire fix.
     */
    nd_panel_cfg sh, ssd;
    nd_module_config(ND_MOD_SH1106_128X64_1IN3, &sh);
    nd_module_config(ND_MOD_SSD1306_128X64_0IN96, &ssd);

    ND_ASSERT_EQ(sh.width, ssd.width);        /* same visible size */
    ND_ASSERT_EQ(sh.height, ssd.height);

    ND_ASSERT_EQ(sh.mem_width, 132);          /* but not the same memory */
    ND_ASSERT_EQ(ssd.mem_width, 128);
    ND_ASSERT_EQ(sh.col_start, 2);            /* the fix */
    ND_ASSERT_EQ(ssd.col_start, 0);

    /* And they are different controllers, so different drivers. */
    ND_ASSERT_EQ(nd_module_controller(ND_MOD_SH1106_128X64_1IN3), ND_CTRL_SH1106);
    ND_ASSERT_EQ(nd_module_controller(ND_MOD_SSD1306_128X64_0IN96), ND_CTRL_SSD1306);
}

ND_TEST(mono_modules_are_1bpp_and_colour_modules_are_rgb565)
{
    nd_panel_cfg mono, colour;
    nd_module_config(ND_MOD_SSD1306_128X64_0IN96, &mono);
    nd_module_config(ND_MOD_ST7789_240X240_1IN3, &colour);
    ND_ASSERT_EQ(mono.pixfmt, ND_FMT_MONO);
    ND_ASSERT_EQ(colour.pixfmt, ND_FMT_RGB565);
}

ND_TEST(ili9341_and_gc9a01_are_bgr)
{
    /* Both are near-universally wired BGR; getting this wrong swaps red and
       blue, the single most common "colours are wrong" report. */
    nd_panel_cfg a, b;
    nd_module_config(ND_MOD_ILI9341_240X320_2IN4, &a);
    nd_module_config(ND_MOD_GC9A01_240X240_1IN28, &b);
    ND_ASSERT_EQ(a.order, ND_ORDER_BGR);
    ND_ASSERT_EQ(b.order, ND_ORDER_BGR);
}

ND_TEST(gc9a01_memory_matches_its_glass)
{
    /* Unlike ST7789, the round GC9A01 has no spare memory, so no offsets. */
    nd_panel_cfg c;
    nd_module_config(ND_MOD_GC9A01_240X240_1IN28, &c);
    ND_ASSERT_EQ(c.mem_width, 240);
    ND_ASSERT_EQ(c.mem_height, 240);
    ND_ASSERT_EQ(c.col_start, 0);
    ND_ASSERT_EQ(c.row_start, 0);
}

#if ND_MODULE_NAMES
ND_TEST(every_module_has_a_name)
{
    nd_module_id id;
    for (id = (nd_module_id)(ND_MODULE_UNKNOWN + 1); id < ND_MODULE_COUNT;
         id = (nd_module_id)(id + 1)) {
        const char *n = nd_module_name(id);
        if (!n || !n[0]) ND_FAIL("module %d has no name", (int)id);
        /* A name array shorter than the enum returns the wrong string rather
           than crashing, so check it is not the fallback. */
        if (strcmp(n, "unknown") == 0)
            ND_FAIL("module %d fell through to \"unknown\"", (int)id);
    }
}
#endif

static const nd_test_case CASES[] = {
    ND_CASE(every_id_has_an_entry),
    ND_CASE(the_visible_window_always_fits_inside_controller_memory),
    ND_CASE(unknown_ids_are_rejected_rather_than_defaulted),
    ND_CASE(waveshare_147_rotated_window),
    ND_CASE(waveshare_183_rev2_portrait_origin),
    ND_CASE(st7789_variants_share_memory_but_differ_in_window),
    ND_CASE(st7735_tabs_are_distinct_entries),
    ND_CASE(sh1106_is_not_an_ssd1306),
    ND_CASE(mono_modules_are_1bpp_and_colour_modules_are_rgb565),
    ND_CASE(ili9341_and_gc9a01_are_bgr),
    ND_CASE(gc9a01_memory_matches_its_glass),
#if ND_MODULE_NAMES
    ND_CASE(every_module_has_a_name),
#endif
};

int main(void)
{
    int fail = nd_test_run("module database", CASES, sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
