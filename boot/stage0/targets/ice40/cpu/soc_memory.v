/*
 * Titi SoC Memory and IO Subsystem
 *
 * Maps:
 * 0x0000_0000 - 0x0000_2000: Block RAM (8KB)
 * 0x1000_0000 - 0x1000_0004: UART Control
 *
 * UART Registers:
 * 0x1000_0000: TX/RX Data (R/W)
 * 0x1000_0004: Status (Read Only)
 *     Bit 0: TX Ready
 *     Bit 1: RX Ready
 */

module soc_memory (
    input clk,
    input resetn,
    
    // CPU Interface
    input [31:0] mem_addr,
    input [31:0] mem_wdata,
    input [3:0]  mem_wstrb,
    input        mem_valid,
    output [31:0] mem_rdata,
    output reg        mem_ready,
    
    // Hardware IO
    input  uart_rx,
    output uart_tx,
    output [3:0] debug_leds
);

    // --- Block RAM (8KB) ---
    // iCE40 BRAMs are 4Kbit each. 8KB = 64kbit = 16 blocks
    reg [31:0] ram [0:2047]; 
    
    initial begin
        $readmemh("titi_ice40.hex", ram);
    end


    // --- UART Subsystem ---
    localparam UART_BIT_TIME = 12_000_000 / 115200;

    // RX Signals
    reg [3:0] rx_state = 0;
    reg [7:0] rx_counter = 0;
    reg [2:0] rx_bit_count = 0;
    reg [7:0] rx_data = 0;
    reg rx_ready_flag = 0; // Latched ready
    reg rx_pulse = 0;      // Single cycle pulse from RX logic

    // RX Logic
    always @(posedge clk) begin
        if (resetn == 0) begin
            rx_state <= 0;
            rx_counter <= 0;
            rx_pulse <= 0;
        end else begin
            rx_pulse <= 0;
            case (rx_state)
                0: begin // Idle
                    if (uart_rx == 0) begin // Start bit
                        if (rx_counter == (UART_BIT_TIME / 2)) begin
                            rx_state <= 1;
                            rx_counter <= 0;
                            rx_bit_count <= 0;
                        end else begin
                            rx_counter <= rx_counter + 1;
                        end
                    end else begin
                        rx_counter <= 0;
                    end
                end
                1: begin // Data bits
                    if (rx_counter == UART_BIT_TIME - 1) begin
                        rx_data[rx_bit_count] <= uart_rx;
                        rx_counter <= 0;
                        if (rx_bit_count == 7) begin
                            rx_state <= 2;
                        end else begin
                            rx_bit_count <= rx_bit_count + 1;
                        end
                    end else begin
                        rx_counter <= rx_counter + 1;
                    end
                end
                2: begin // Stop bit
                    if (rx_counter == UART_BIT_TIME - 1) begin
                        rx_state <= 0;
                        rx_counter <= 0;
                        rx_pulse <= 1; // Pulse ready
                    end else begin
                        rx_counter <= rx_counter + 1;
                    end
                end
            endcase
        end
    end

    // TX Signals
    reg [3:0] tx_state = 0;
    reg [7:0] tx_counter = 0;
    reg [2:0] tx_bit_count = 0;
    reg [7:0] tx_data = 0;
    reg tx_busy = 0;
    reg tx_start = 0;

    // TX Logic
    always @(posedge clk) begin
        if (resetn == 0) begin
            tx_state <= 0;
            tx_counter <= 0;
            uart_tx <= 1;
            tx_busy <= 0;
        end else begin
            case (tx_state)
                0: begin // Idle
                    uart_tx <= 1;
                    if (tx_start) begin
                        tx_state <= 1;
                        tx_counter <= 0;
                        tx_bit_count <= 0;
                        tx_busy <= 1;
                    end else begin
                        tx_busy <= 0;
                    end
                end
                1: begin // Start bit
                    uart_tx <= 0;
                    if (tx_counter == UART_BIT_TIME - 1) begin
                        tx_state <= 2;
                        tx_counter <= 0;
                    end else begin
                        tx_counter <= tx_counter + 1;
                    end
                end
                2: begin // Data bits
                    uart_tx <= tx_data[tx_bit_count];
                    if (tx_counter == UART_BIT_TIME - 1) begin
                        tx_counter <= 0;
                        if (tx_bit_count == 7) begin
                            tx_state <= 3;
                        end else begin
                            tx_bit_count <= tx_bit_count + 1;
                        end
                    end else begin
                        tx_counter <= tx_counter + 1;
                    end
                end
                3: begin // Stop bit
                    uart_tx <= 1;
                    if (tx_counter == UART_BIT_TIME - 1) begin
                        tx_state <= 0;
                        tx_counter <= 0;
                        // tx_busy clears next cycle
                    end else begin
                        tx_counter <= tx_counter + 1;
                    end
                end
            endcase
        end
    end

    // --- Memory Access Logic ---
    // Separate Block RAM inference block
    reg [31:0] ram_rdata;
    always @(posedge clk) begin
        if (mem_valid && mem_addr[31:28] == 0) begin
            if (mem_wstrb != 0)
                ram[mem_addr[12:2]] <= mem_wdata;
            ram_rdata <= ram[mem_addr[12:2]];
        end
    end

    // IO and Bus Logic
    reg [31:0] io_rdata;
    
    // MUX for Read Data
    assign mem_rdata = (mem_addr[31:28] == 4'h1) ? io_rdata : ram_rdata;

    always @(posedge clk) begin
        if (resetn == 0) begin
            mem_ready <= 0;
            io_rdata <= 0;
            rx_ready_flag <= 0;
            tx_start <= 0;
        end else begin
            mem_ready <= 0;
            tx_start <= 0; // Auto clear start strobe

            // Latch RX ready
            if (rx_pulse) rx_ready_flag <= 1;

            if (mem_valid && !mem_ready) begin
                mem_ready <= 1; 
                
                // Mux RAM or IO
                if (mem_addr[31:28] == 4'h1) begin // 0x1000_XXXX -> IO
                    case (mem_addr[3:0])
                        4'h0: begin 
                            io_rdata <= {24'b0, rx_data}; 
                            rx_ready_flag <= 0; // Clear ready on read
                        end
                        4'h4: io_rdata <= {30'b0, rx_ready_flag, !tx_busy}; // Bit 1: RX, Bit 0: TX Ready
                        default: io_rdata <= 0;
                    endcase
                    
                    // Write Logic
                    if (mem_wstrb != 0) begin
                        if (mem_addr[3:0] == 4'h0) begin
                            // UART TX Write
                            tx_data <= mem_wdata[7:0];
                            tx_start <= 1;
                        end
                    end
                end 
            end
        end
    end
    
    assign debug_leds = mem_addr[3:0]; 

endmodule
