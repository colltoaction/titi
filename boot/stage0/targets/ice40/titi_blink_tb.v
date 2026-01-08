`timescale 1ns/1ps

module titi_blink_tb;
    reg clk;
    reg rst;
    wire [3:0] led;
    wire uart_tx;

    // Instantiate the TITI blink module
    titi_blink dut (
        .clk(clk),
        .rst(rst),
        .led(led),
        .uart_tx(uart_tx)
    );

    // Clock generation (12 MHz = 83.33ns period)
    initial begin
        clk = 0;
        forever #41.67 clk = ~clk;  // 83.33ns / 2
    end

    // Test stimulus
    initial begin
        $dumpfile("titi_blink.vcd");
        $dumpvars(0, titi_blink_tb);

        // Reset
        rst = 1;
        #1000;
        rst = 0;

        // Run for enough time to see the full TITI sequence
        // Total sequence time: ~5 seconds at 12MHz
        // For simulation, we'll speed this up or run shorter
        #100000000;  // 100ms of simulation time

        $display("Simulation complete");
        $display("View waveform with: gtkwave titi_blink.vcd");
        $finish;
    end

    // Monitor LED changes
    initial begin
        $monitor("Time=%0t rst=%b led=%b uart_tx=%b", 
                 $time, rst, led, uart_tx);
    end

    // Decode Morse pattern
    reg [3:0] last_led;
    initial begin
        last_led = 4'b0000;
        forever begin
            @(led);
            if (led != last_led) begin
                if (led == 4'b1111)
                    $display("[%0t] DASH (T) - All LEDs ON", $time);
                else if (led == 4'b0011)
                    $display("[%0t] DOT (I) - LEDs 0-1 ON", $time);
                else if (led == 4'b1100)
                    $display("[%0t] DOT (I) - LEDs 2-3 ON", $time);
                else if (led == 4'b0000)
                    $display("[%0t] GAP - All LEDs OFF", $time);
                last_led = led;
            end
        end
    end

endmodule
