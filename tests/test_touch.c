/*
 * Touch: calibration, rotation, and the two controller families.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Resistive and capacitive panels behave nothing alike, and most touch bugs
 * come from code that treats them the same. These tests pin the boundary: raw
 * counts versus pixels, calibration required versus not, and the rotation step
 * that everybody forgets.
 */

#include "nd_test.h"
#include "nd_xpt2046.h"
#include "nd_ft6x36.h"

#include <stdio.h>
#include <string.h>

extern nd_recorder nd_stub_rec;
void nd_stub_reset(void);
void nd_stub_set_miso(const nd_u8 *data, nd_u8 len);

#define PIN_CS   3
#define PIN_IRQ  6

static nd_bus   bus;
static nd_touch touch;

static void wire_spi(void)
{
    nd_spi_cfg spi;
    spi.sck = 10; spi.mosi = 11; spi.miso = 12;
    spi.cs = PIN_CS; spi.hz = 2000000UL; spi.mode = ND_SPI_MODE0; spi.bus_index = 0;
    nd_stub_reset();
    nd_bus_spi_setup(&bus, &spi, ND_PIN_NONE, ND_PIN_NONE, ND_PIN_NONE);
}

static void wire_i2c(void)
{
    nd_i2c_cfg i2c;
    i2c.sda = ND_PIN_NONE; i2c.scl = ND_PIN_NONE;
    i2c.hz = 400000UL; i2c.addr = ND_FT6X36_ADDR; i2c.bus_index = 0;
    nd_stub_reset();
    nd_bus_i2c_setup(&bus, &i2c, ND_PIN_NONE);
}

/* =====================================================================
 * The resistive / capacitive boundary
 * ===================================================================== */

ND_TEST(an_uncalibrated_resistive_panel_refuses_to_report_coordinates)
{
    /*
     * The most important behaviour here. A resistive panel reports raw ADC
     * counts whose meaning depends on the film, so without calibration there
     * is no mapping to pixels. Returning the counts as though they were
     * coordinates would put touches in plausible wrong places and send the
     * user hunting through their UI code instead of calling the calibration
     * routine.
     */
    nd_touch_state st;
    wire_spi();
    nd_xpt2046_init(&touch, &bus, ND_PIN_NONE);

    ND_ASSERT_EQ(touch.resistive, ND_TRUE);
    ND_ASSERT_EQ(touch.calib.valid, ND_FALSE);
    ND_ASSERT_EQ(nd_touch_read(&touch, &st), ND_ERR_UNSUPPORTED);
}

ND_TEST(a_capacitive_panel_needs_no_calibration)
{
    /* It already reports pixels in the panel's frame, so it is usable the
       moment it initialises. */
    wire_i2c();
    nd_ft6x36_init(&touch, &bus, ND_PIN_NONE, ND_PIN_NONE);
    ND_ASSERT_EQ(touch.resistive, ND_FALSE);
    ND_ASSERT_EQ(touch.calib.valid, ND_TRUE);
}

/* =====================================================================
 * Calibration
 * ===================================================================== */

static void setup_calibrated(nd_coord w, nd_coord h)
{
    wire_spi();
    nd_xpt2046_init(&touch, &bus, ND_PIN_NONE);
    nd_touch_set_display(&touch, w, h, ND_ROT_0);
    {
        /* Typical XPT2046 span: roughly 200..3900 counts across the panel.
           Calibration points are inset from the corners, as they must be --
           touching an exact corner is unreliable. */
        nd_result r = nd_touch_calibrate_2pt(&touch,
            (nd_coord)(w / 10), (nd_coord)(h / 10), 570, 570,
            (nd_coord)(w - w / 10), (nd_coord)(h - h / 10), 3530, 3530);
        ND_ASSERT_EQ(r, ND_OK);
    }
}

ND_TEST(two_point_calibration_extrapolates_to_the_edges)
{
    /*
     * The calibration points are inset by a tenth, so the raw values at the
     * true edges have to be projected outward. Taking the touched values as
     * the extremes would compress the mapping and leave the outer tenth of
     * the screen unreachable.
     */
    setup_calibrated(240, 320);
    ND_ASSERT_EQ(touch.calib.valid, ND_TRUE);
    /* 570..3530 over 80% of the span extrapolates to about 200..3900. */
    ND_ASSERT_TRUE(touch.calib.raw_x_min < 400);
    ND_ASSERT_TRUE(touch.calib.raw_x_max > 3700);
}

ND_TEST(calibration_rejects_points_too_close_to_separate)
{
    /*
     * Happens when the user taps nearly the same spot twice, or when the
     * panel is not responding and both reads returned the same value.
     * Accepting it yields an enormous scale factor and a mapping that looks
     * like a driver fault.
     */
    wire_spi();
    nd_xpt2046_init(&touch, &bus, ND_PIN_NONE);
    nd_touch_set_display(&touch, 240, 320, ND_ROT_0);

    ND_ASSERT_EQ(nd_touch_calibrate_2pt(&touch, 24, 32, 2000, 2000,
                                                216, 288, 2010, 2010),
                 ND_ERR_PARAM);
    ND_ASSERT_EQ(touch.calib.valid, ND_FALSE);
}

ND_TEST(calibration_records_an_inverted_axis_rather_than_clamping_it)
{
    /*
     * Many panels are wired so raw counts DECREASE as the coordinate
     * increases. That is normal, not an error, and must be recorded -- a
     * driver that clamps the span to a positive range silently mirrors the
     * axis instead.
     */
    wire_spi();
    nd_xpt2046_init(&touch, &bus, ND_PIN_NONE);
    nd_touch_set_display(&touch, 240, 320, ND_ROT_0);

    ND_ASSERT_EQ(nd_touch_calibrate_2pt(&touch, 24, 32, 3530, 3530,
                                                216, 288, 570, 570), ND_OK);
    ND_ASSERT_EQ(touch.calib.invert_x, ND_TRUE);
    ND_ASSERT_EQ(touch.calib.invert_y, ND_TRUE);
    ND_ASSERT_TRUE(touch.calib.raw_x_min < touch.calib.raw_x_max);
}

/* =====================================================================
 * Rotation - the classic forgotten step
 * ===================================================================== */

ND_TEST(rotation_is_applied_to_touch_coordinates)
{
    /*
     * The bug this prevents is memorable: buttons that work in portrait and
     * land somewhere else in landscape, because the display was rotated and
     * the touch mapping was not. Doing it in the touch layer means UI code
     * never has to think about it.
     */
    nd_coord x, y;

    /* A capacitive panel, so the reported values are already pixels. */
    wire_i2c();
    nd_ft6x36_init(&touch, &bus, ND_PIN_NONE, ND_PIN_NONE);
    nd_touch_set_display(&touch, 240, 320, ND_ROT_0);

    {
        /* One touch at (10, 20): count, then XH XL YH YL weight area. */
        static const nd_u8 frame[13] = {
            0x01, 0x00, 0x0A, 0x00, 0x14, 0, 0,
            0, 0, 0, 0, 0, 0
        };
        nd_touch_state st;

        nd_stub_set_miso(frame, sizeof frame);
        ND_ASSERT_EQ(nd_touch_read(&touch, &st), ND_OK);
        ND_ASSERT_EQ(st.count, 1);
        ND_ASSERT_EQ(st.p[0].x, 10);
        ND_ASSERT_EQ(st.p[0].y, 20);

        /* Same raw frame, rotated 180: the point moves to the far corner. */
        nd_touch_set_display(&touch, 240, 320, ND_ROT_180);
        nd_stub_set_miso(frame, sizeof frame);
        ND_ASSERT_EQ(nd_touch_read(&touch, &st), ND_OK);
        ND_ASSERT_EQ(st.p[0].x, 229);      /* 240 - 1 - 10 */
        ND_ASSERT_EQ(st.p[0].y, 299);      /* 320 - 1 - 20 */

        /* And at 90 the axes exchange. */
        nd_touch_set_display(&touch, 240, 320, ND_ROT_90);
        nd_stub_set_miso(frame, sizeof frame);
        ND_ASSERT_EQ(nd_touch_read(&touch, &st), ND_OK);
        ND_ASSERT_EQ(st.p[0].x, 299);      /* 320 - 1 - 20 */
        ND_ASSERT_EQ(st.p[0].y, 10);
    }
    ND_UNUSED(x); ND_UNUSED(y);
}

/* =====================================================================
 * FT6x36 frame decoding
 * ===================================================================== */

ND_TEST(the_event_flag_is_masked_off_the_coordinate)
{
    /*
     * Only the low four bits of the high octet are coordinate; the top two
     * are an event flag. A lift event sets bit 6, so an unmasked read makes
     * the X coordinate jump by 1024 at the exact moment a finger is
     * released -- which shows up as a stray tap in the corner.
     */
    static const nd_u8 frame[13] = {
        0x01,
        0x40 | 0x00, 0x0A,      /* event = lift, X = 10 */
        0x00, 0x14,
        0, 0, 0, 0, 0, 0, 0, 0
    };
    nd_touch_state st;

    wire_i2c();
    nd_ft6x36_init(&touch, &bus, ND_PIN_NONE, ND_PIN_NONE);
    nd_touch_set_display(&touch, 240, 320, ND_ROT_0);

    nd_stub_set_miso(frame, sizeof frame);
    ND_ASSERT_EQ(nd_touch_read(&touch, &st), ND_OK);
    ND_ASSERT_EQ(st.p[0].x, 10);      /* not 1034 */
}

ND_TEST(a_nonsense_touch_count_is_clamped)
{
    /* The count register occasionally reads 0x0F between frames. Trusting it
       would index past the buffer. */
    static const nd_u8 frame[13] = { 0x0F, 0,0,0,0,0,0,0,0,0,0,0,0 };
    nd_touch_state st;

    wire_i2c();
    nd_ft6x36_init(&touch, &bus, ND_PIN_NONE, ND_PIN_NONE);
    nd_stub_set_miso(frame, sizeof frame);
    ND_ASSERT_EQ(nd_touch_read(&touch, &st), ND_OK);
    ND_ASSERT_EQ(st.count, 0);
}

ND_TEST(two_touch_points_are_reported_with_stable_ids)
{
    /* The ID lives in the high nibble of the Y high octet and is what makes
       drag tracking possible across frames. */
    static const nd_u8 frame[13] = {
        0x02,
        0x00, 0x0A, 0x00, 0x14, 0, 0,          /* p0 id 0 at (10,20)  */
        0x00, 0x32, 0x10, 0x3C, 0, 0           /* p1 id 1 at (50,60)  */
    };
    nd_touch_state st;

    wire_i2c();
    nd_ft6x36_init(&touch, &bus, ND_PIN_NONE, ND_PIN_NONE);
    nd_touch_set_display(&touch, 240, 320, ND_ROT_0);

    nd_stub_set_miso(frame, sizeof frame);
    ND_ASSERT_EQ(nd_touch_read(&touch, &st), ND_OK);
    ND_ASSERT_EQ(st.count, 2);
    ND_ASSERT_EQ(st.p[0].id, 0);
    ND_ASSERT_EQ(st.p[1].id, 1);
    ND_ASSERT_EQ(st.p[1].x, 50);
    ND_ASSERT_EQ(st.p[1].y, 60);
}

/* =====================================================================
 * IRQ handling
 * ===================================================================== */

ND_TEST(without_an_irq_pin_pending_always_says_look)
{
    /*
     * Honest rather than convenient: with no interrupt line there is no way
     * to know without asking, so "pending" means "you will have to poll", not
     * "there is a touch".
     */
    wire_i2c();
    nd_ft6x36_init(&touch, &bus, ND_PIN_NONE, ND_PIN_NONE);
    ND_ASSERT_EQ(nd_touch_pending(&touch), ND_TRUE);
}

ND_TEST(an_irq_pin_avoids_the_bus_entirely)
{
    /* These controllers assert the line LOW while touched. Checking the pin
       costs nothing, where polling costs a transaction on a bus the display
       is usually sharing. */
    wire_i2c();
    nd_ft6x36_init(&touch, &bus, PIN_IRQ, ND_PIN_NONE);

    nd_hal_gpio_write(PIN_IRQ, ND_HIGH);
    ND_ASSERT_EQ(nd_touch_pending(&touch), ND_FALSE);

    nd_hal_gpio_write(PIN_IRQ, ND_LOW);
    ND_ASSERT_EQ(nd_touch_pending(&touch), ND_TRUE);
}

/* =====================================================================
 * XPT2046 wire format
 * ===================================================================== */

ND_TEST(xpt2046_uses_differential_mode)
{
    /*
     * Bit 2 clear selects differential, which references the reading to the
     * panel's own drive voltage and cancels supply variation. Single-ended
     * readings drift with the rail, so coordinates move as a battery
     * discharges -- a fault that looks like a failing panel.
     */
    char err[256] = {0};
    wire_spi();
    nd_xpt2046_init(&touch, &bus, ND_PIN_NONE);

    /* The init dummy conversion selects channel X: 0xD0, differential. */
    ND_ASSERT_EQ(nd_rec_find(&nd_stub_rec, "D:D0", err, sizeof err), 0);
    ND_ASSERT_TRUE((0xD0u & 0x04u) == 0);   /* bit 2 clear = differential */
}

static const nd_test_case CASES[] = {
    ND_CASE(an_uncalibrated_resistive_panel_refuses_to_report_coordinates),
    ND_CASE(a_capacitive_panel_needs_no_calibration),
    ND_CASE(two_point_calibration_extrapolates_to_the_edges),
    ND_CASE(calibration_rejects_points_too_close_to_separate),
    ND_CASE(calibration_records_an_inverted_axis_rather_than_clamping_it),
    ND_CASE(rotation_is_applied_to_touch_coordinates),
    ND_CASE(the_event_flag_is_masked_off_the_coordinate),
    ND_CASE(a_nonsense_touch_count_is_clamped),
    ND_CASE(two_touch_points_are_reported_with_stable_ids),
    ND_CASE(without_an_irq_pin_pending_always_says_look),
    ND_CASE(an_irq_pin_avoids_the_bus_entirely),
    ND_CASE(xpt2046_uses_differential_mode),
};

int main(void)
{
    int fail = nd_test_run("touch", CASES, sizeof CASES / sizeof CASES[0]);
    printf("TOTAL: %d run, %d failed\n", nd_test_total_run, nd_test_total_fail);
    return fail ? 1 : 0;
}
