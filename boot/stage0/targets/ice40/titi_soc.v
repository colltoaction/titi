/*
 * Titi Boot SoC Top Level
 * Wraps the RISC-V Core and Memory Subsystem
 */

module titi_soc (
    input clk,
    input rst_n, // Active Low (PIN 37)
    
    // UART
    input  uart_rx,
    output uart_tx,
    
    // LEDs
    output [3:0] led
);

    wire resetn = rst_n; // No special POR needed if using external reset or PLL lock

    // Bus Signals
    wire [31:0] mem_addr;
    wire [31:0] mem_wdata;
    wire [3:0]  mem_wstrb;
    wire        mem_valid;
    wire [31:0] mem_rdata;
    wire        mem_ready;
    
    // CPU Instantiation
    riscv_core cpu (
        .clk(clk),
        .resetn(resetn),
        .mem_addr(mem_addr),
        .mem_wdata(mem_wdata),
        .mem_wstrb(mem_wstrb),
        .mem_valid(mem_valid),
        .mem_rdata(mem_rdata),
        .mem_ready(mem_ready),
        .timer_irq(1'b0) // No interrupts for now
    );
    
    // Memory & IO Instantiation
    soc_memory mem (
        .clk(clk),
        .resetn(resetn),
        .mem_addr(mem_addr),
        .mem_wdata(mem_wdata),
        .mem_wstrb(mem_wstrb),
        .mem_valid(mem_valid),
        .mem_rdata(mem_rdata),
        .mem_ready(mem_ready),
        .uart_rx(uart_rx),
        .uart_tx(uart_tx),
        .debug_leds(led)
    );

endmodule
