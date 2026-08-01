/*
 * Testbench for nd_spi_master.
 *
 * Copyright 2026 dunknowcoding (NiusRobotLab)
 * SPDX-License-Identifier: Apache-2.0
 *
 * Recovers octets by sampling MOSI on the rising edge of SCK -- exactly as a
 * real panel does -- rather than by inspecting the DUT's internals. That means
 * the test would catch a shift register that happens to hold the right value
 * while clocking it out at the wrong time, which an internal probe would not.
 */

`timescale 1ns / 1ps
`default_nettype none

module tb_nd_spi_master;

    reg         clk = 0;
    reg         rst_n = 0;
    reg         start = 0;
    reg  [7:0]  data_in = 8'h00;
    reg         is_cmd = 0;
    reg  [15:0] repeat_count = 0;
    wire        busy, done, sck, mosi, cs_n, dc;

    integer errors = 0;
    integer captured_count = 0;

    /* What the "panel" saw. */
    reg [7:0]   captured [0:63];
    reg         captured_dc [0:63];

    always #5 clk = ~clk;      /* 100 MHz */

    nd_spi_master #(.CLK_DIV(2)) dut (
        .clk(clk), .rst_n(rst_n),
        .start(start), .data_in(data_in), .is_cmd(is_cmd),
        .repeat_count(repeat_count),
        .busy(busy), .done(done),
        .sck(sck), .mosi(mosi), .cs_n(cs_n), .dc(dc)
    );

    /* --- the receiving end, behaving like a panel --------------------- */
    reg [7:0]  rx = 8'h00;
    reg [3:0]  rx_bits = 0;

    always @(posedge sck) begin
        if (!cs_n) begin
            rx      <= {rx[6:0], mosi};
            rx_bits <= rx_bits + 1'b1;
            if (rx_bits == 7) begin
                captured[captured_count]    <= {rx[6:0], mosi};
                captured_dc[captured_count] <= dc;
                captured_count              <= captured_count + 1;
                rx_bits                     <= 0;
            end
        end
    end

    task send(input [7:0] value, input cmd, input [15:0] reps);
        begin
            @(negedge clk);
            data_in      = value;
            is_cmd       = cmd;
            repeat_count = reps;
            start        = 1;
            @(negedge clk);
            start = 0;
            wait (done);
            @(negedge clk);
        end
    endtask

    task expect_octet(input integer idx, input [7:0] value, input exp_dc,
                      input [127:0] label);
        begin
            if (captured[idx] !== value) begin
                $display("FAIL %0s: octet %0d was %02x, expected %02x",
                         label, idx, captured[idx], value);
                errors = errors + 1;
            end else if (captured_dc[idx] !== exp_dc) begin
                $display("FAIL %0s: octet %0d D/C was %b, expected %b",
                         label, idx, captured_dc[idx], exp_dc);
                errors = errors + 1;
            end else begin
                $display("  ok  %0s: octet %0d = %02x, D/C = %b",
                         label, idx, value, exp_dc);
            end
        end
    endtask

    initial begin
        $dumpfile("tb_nd_spi_master.vcd");
        $dumpvars(0, tb_nd_spi_master);

        repeat (4) @(posedge clk);
        rst_n = 1;
        repeat (4) @(posedge clk);

        if (cs_n !== 1'b1) begin
            /* CS must idle HIGH. A master that leaves it low holds the panel
               selected between transfers and corrupts any other device
               sharing the bus. */
            $display("FAIL: cs_n did not idle high after reset");
            errors = errors + 1;
        end

        /* A command octet: D/C must be LOW for the whole transfer. */
        send(8'h2A, 1'b1, 16'd1);
        expect_octet(0, 8'h2A, 1'b0, "command");

        /* A data octet: D/C high. */
        send(8'hF8, 1'b0, 16'd1);
        expect_octet(1, 8'hF8, 1'b1, "data");

        /* Alternating bits, to catch a shift direction error that a
           symmetric pattern like 0xFF or 0x00 would hide entirely. */
        send(8'hA5, 1'b0, 16'd1);
        expect_octet(2, 8'hA5, 1'b1, "MSB-first");

        /* The fill path: one start, four identical octets on the wire. This
           is what makes a screen clear a single transaction instead of
           153,600 of them. */
        send(8'h5A, 1'b0, 16'd4);
        expect_octet(3, 8'h5A, 1'b1, "fill[0]");
        expect_octet(4, 8'h5A, 1'b1, "fill[1]");
        expect_octet(5, 8'h5A, 1'b1, "fill[2]");
        expect_octet(6, 8'h5A, 1'b1, "fill[3]");

        if (captured_count !== 7) begin
            $display("FAIL: %0d octets on the wire, expected 7", captured_count);
            errors = errors + 1;
        end

        /* repeat_count of 0 must send once, not zero times and not 65536. */
        send(8'h11, 1'b1, 16'd0);
        expect_octet(7, 8'h11, 1'b0, "repeat_count=0 sends once");
        if (captured_count !== 8) begin
            $display("FAIL: repeat_count=0 produced %0d octets total",
                     captured_count);
            errors = errors + 1;
        end

        if (cs_n !== 1'b1) begin
            $display("FAIL: cs_n not released after the final transfer");
            errors = errors + 1;
        end

        $display("--------------------------------------------------");
        if (errors == 0) $display("PASS: all SPI master checks");
        else             $display("FAIL: %0d error(s)", errors);
        $display("--------------------------------------------------");

        if (errors != 0) $fatal(1);
        $finish;
    end

    /* A hang is a real failure mode for a state machine with a divider, and
       without this the simulation would just run forever. */
    initial begin
        #500000;
        $display("FAIL: timeout - the state machine never completed");
        $fatal(1);
    end

endmodule

`default_nettype wire
