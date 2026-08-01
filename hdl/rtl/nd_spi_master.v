/*
 * NiusDisplay - SPI master for display panels.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * A display SPI master is not a general-purpose one, and the differences are
 * what this module is for:
 *
 *   TRANSMIT ONLY. Panels are written, not read. Dropping MISO removes a
 *   shift register, a synchroniser and the sample-timing question entirely.
 *
 *   D/C IS PART OF THE TRANSFER. Every octet is a command or data, and the
 *   distinction is carried on a pin that must be stable for the whole octet.
 *   Making it an input to the transfer rather than a separate register the
 *   CPU has to set beforehand removes the race that causes a byte to be
 *   interpreted as the wrong kind.
 *
 *   A FILL PATH. Clearing a 320x240 panel is 153,600 octets of the same two
 *   values. Feeding those one at a time from a soft core wastes most of the
 *   bus; `repeat_count` lets the hardware do it.
 *
 * CPOL/CPHA are fixed at mode 0, which every panel in the NiusDisplay
 * catalogue uses. Supporting all four modes would cost a mux on the clock
 * edge for a case that has not arisen.
 */

`default_nettype none

module nd_spi_master #(
    /* Half-period in system clocks. SCK frequency is clk / (2*CLK_DIV).
       Minimum 1, giving clk/2 -- the fastest a synchronous master can go. */
    parameter integer CLK_DIV = 2
) (
    input  wire        clk,
    input  wire        rst_n,

    /* --- command interface --- */
    input  wire        start,        /* pulse to begin a transfer  */
    input  wire [7:0]  data_in,
    input  wire        is_cmd,       /* 1 = command (D/C low)      */
    input  wire [15:0] repeat_count, /* 0 or 1 sends data_in once  */
    output wire        busy,
    output reg         done,         /* one-cycle pulse at the end */

    /* --- panel pins --- */
    output reg         sck,
    output reg         mosi,
    output reg         cs_n,
    output reg         dc
);

    localparam ST_IDLE  = 2'd0;
    localparam ST_SETUP = 2'd1;
    localparam ST_SHIFT = 2'd2;
    localparam ST_TAIL  = 2'd3;

    reg [1:0]  state;
    reg [7:0]  shreg;
    reg [2:0]  bit_idx;
    reg [15:0] remaining;
    reg [15:0] divcnt;
    reg        phase;          /* 0 = first half of SCK, 1 = second */

    assign busy = (state != ST_IDLE);

    wire tick = (divcnt == 0);

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state     <= ST_IDLE;
            sck       <= 1'b0;
            mosi      <= 1'b0;
            cs_n      <= 1'b1;
            dc        <= 1'b1;
            done      <= 1'b0;
            shreg     <= 8'h00;
            bit_idx   <= 3'd0;
            remaining <= 16'd0;
            divcnt    <= 16'd0;
            phase     <= 1'b0;
        end else begin
            done <= 1'b0;

            /* Free-running divider, reloaded on every tick. Counting down
               rather than comparing up keeps the comparison against zero. */
            if (divcnt != 0) divcnt <= divcnt - 1'b1;

            case (state)
            ST_IDLE: begin
                sck  <= 1'b0;
                if (start) begin
                    shreg     <= data_in;
                    /* D/C is captured WITH the data, so it cannot change
                       under a transfer that is already in flight. */
                    dc        <= ~is_cmd;
                    cs_n      <= 1'b0;
                    bit_idx   <= 3'd7;
                    remaining <= (repeat_count == 0) ? 16'd1 : repeat_count;
                    divcnt    <= CLK_DIV[15:0] - 1'b1;
                    phase     <= 1'b0;
                    state     <= ST_SETUP;
                end
            end

            /* Mode 0: data is presented while SCK is low and sampled by the
               panel on the RISING edge, so MOSI must settle a full half-period
               before the clock goes high. */
            ST_SETUP: begin
                mosi   <= shreg[7];
                sck    <= 1'b0;
                if (tick) begin
                    divcnt <= CLK_DIV[15:0] - 1'b1;
                    state  <= ST_SHIFT;
                    phase  <= 1'b0;
                end
            end

            ST_SHIFT: begin
                if (tick) begin
                    divcnt <= CLK_DIV[15:0] - 1'b1;
                    if (phase == 1'b0) begin
                        sck   <= 1'b1;      /* rising edge: panel samples */
                        phase <= 1'b1;
                    end else begin
                        sck   <= 1'b0;
                        phase <= 1'b0;
                        if (bit_idx == 0) begin
                            /* Octet complete. A repeat reloads the same value
                               without returning to idle, which is what makes
                               a screen clear one transaction. */
                            if (remaining > 1) begin
                                remaining <= remaining - 1'b1;
                                shreg     <= data_in;
                                bit_idx   <= 3'd7;
                                state     <= ST_SETUP;
                            end else begin
                                state <= ST_TAIL;
                            end
                        end else begin
                            shreg   <= {shreg[6:0], 1'b0};
                            /*
                             * MOSI must be re-presented on every falling edge,
                             * not only at setup. Assigning it once and letting
                             * the shift register move underneath leaves bit 7
                             * on the wire for all eight bits, so every octet
                             * transmits as 0x00 or 0xFF -- and a symmetric
                             * test pattern would not reveal it.
                             *
                             * shreg[6] rather than shreg[7]: the shift above
                             * is non-blocking, so this reads the value BEFORE
                             * the shift and must pick the bit that is about
                             * to become the new MSB.
                             */
                            mosi    <= shreg[6];
                            bit_idx <= bit_idx - 1'b1;
                        end
                    end
                end
            end

            /* Hold CS low for a further half-period. Releasing it on the same
               edge as the last falling SCK violates the hold time on several
               of the controllers in the catalogue, and the symptom is a single
               corrupt pixel at the end of every window write. */
            ST_TAIL: begin
                if (tick) begin
                    cs_n  <= 1'b1;
                    done  <= 1'b1;
                    state <= ST_IDLE;
                end
            end

            default: state <= ST_IDLE;
            endcase
        end
    end

endmodule

`default_nettype wire
