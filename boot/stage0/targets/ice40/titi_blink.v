// Titi iCE40 REPL - Stage 0 Bootstrap
// Implements a simple UART REPL for controlling LEDs and inspecting state.
// Baud: 115200, Clock: 12 MHz

module titi_blink (
    input wire clk,           // 12 MHz clock
    input wire rst_n,         // Reset (Active Low, PIN 37)
    input wire uart_rx,       // UART RX (PIN 55)
    input wire [3:0] btn,     // 4 Buttons (Active Low)
    output reg uart_tx,       // UART TX (PIN 56)
    output reg [3:0] led      // 4 LEDs (PINS 1-4)
);

    // Timing parameters
    localparam UART_BIT_TIME = 12_000_000 / 115200; // ~104 cycles
    
    // --- Power-on Reset ---
    reg [7:0] por_count = 0;
    wire rst = (por_count < 8'hFF);
    always @(posedge clk) begin
        if (por_count < 8'hFF) por_count <= por_count + 1;
    end

    // --- UART Receiver ---
    reg [3:0] rx_state = 0;
    reg [7:0] rx_counter = 0;
    reg [2:0] rx_bit_count = 0;
    reg [7:0] rx_data = 0;
    reg rx_ready = 0;

    always @(posedge clk) begin
        if (rst) begin
            rx_state <= 0;
            rx_counter <= 0;
            rx_ready <= 0;
        end else begin
            rx_ready <= 0;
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
                        rx_ready <= 1;
                    end else begin
                        rx_counter <= rx_counter + 1;
                    end
                end
            endcase
        end
    end

    // --- UART Transmitter ---
    reg [3:0] tx_state = 0;
    reg [7:0] tx_counter = 0;
    reg [2:0] tx_bit_count = 0;
    reg [7:0] tx_data = 0;
    reg tx_busy = 0;
    reg tx_start = 0;

    always @(posedge clk) begin
        if (rst) begin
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
                    end else begin
                        tx_counter <= tx_counter + 1;
                    end
                end
            endcase
        end
    end

    // --- Morse Engine (Per-LED) ---
    // Letter T: Dash (---)
    // Letter I: Dot Dot (. .)
    // Sync: T and I both fit in a 4-unit cycle.
    // DOT = 250ms, DASH = 750ms.
    
    reg [21:0] unit_timer = 0;
    reg [1:0] unit_count = 0;
    wire morse_t = (unit_count <= 2); // Units 0,1,2 ON (750ms), unit 3 OFF (250ms)
    wire morse_i = (unit_count == 0 || unit_count == 2); // Unit 0 ON, 1 OFF, 2 ON, 3 OFF (Synchronized)
    wire [3:0] morse_leds = {morse_i, morse_t, morse_i, morse_t}; // LED3=I, LED2=T, LED1=I, LED0=T

    // --- Button Debounce & Edge Detection ---
    reg [3:0] btn_sync_0 = 4'b1111;
    reg [3:0] btn_sync_1 = 4'b1111;
    reg [3:0] btn_debounced = 4'b1111;
    reg [17:0] btn_debounce_timer = 0;
    reg [3:0] btn_last = 4'b1111;
    wire [3:0] btn_pressed = ~btn_debounced & btn_last; // Detect falling edge (Active Low)

    always @(posedge clk) begin
        btn_sync_0 <= btn;
        btn_sync_1 <= btn_sync_0;
        
        if (btn_debounce_timer < 240_000) begin // ~20ms debounce
            btn_debounce_timer <= btn_debounce_timer + 1;
        end else begin
            btn_debounce_timer <= 0;
            btn_debounced <= btn_sync_1;
        end
        btn_last <= btn_debounced;
    end

    // --- Titi REPL & Button Logger Logic ---
    reg [3:0] repl_leds = 0;
    reg [2:0] btn_log_state = 0;
    reg [1:0] logged_btn_id = 0;

    always @(posedge clk) begin
        if (rst) begin
            unit_timer <= 0;
            unit_count <= 0;
            repl_leds <= 4'b0000;
            led <= 4'b0000;
            tx_start <= 0;
            btn_log_state <= 0;
        end else begin
            tx_start <= 0;

            // Timer for Morse units (4 units = 1 second)
            if (unit_timer >= 3_000_000 - 1) begin
                unit_timer <= 0;
                unit_count <= unit_count + 1;
            end else begin
                unit_timer <= unit_timer + 1;
            end

            // --- UART Management ---
            // Priority: Button Logging > UART Echo
            if (btn_log_state == 0) begin
                if (btn_pressed[0]) begin logged_btn_id <= 0; btn_log_state <= 1; end
                else if (btn_pressed[1]) begin logged_btn_id <= 1; btn_log_state <= 1; end
                else if (btn_pressed[2]) begin logged_btn_id <= 2; btn_log_state <= 1; end
                else if (btn_pressed[3]) begin logged_btn_id <= 3; btn_log_state <= 1; end
            end

            if (btn_log_state != 0) begin
                case (btn_log_state)
                    1: begin // Send 'B'
                        if (!tx_busy) begin tx_data <= "B"; tx_start <= 1; btn_log_state <= 2; end
                    end
                    2: begin // Send 'T'
                        if (!tx_busy && !tx_start) begin tx_data <= "T"; tx_start <= 1; btn_log_state <= 3; end
                    end
                    3: begin // Send 'N'
                        if (!tx_busy && !tx_start) begin tx_data <= "N"; tx_start <= 1; btn_log_state <= 4; end
                    end
                    4: begin // Send ' '
                        if (!tx_busy && !tx_start) begin tx_data <= " "; tx_start <= 1; btn_log_state <= 5; end
                    end
                    5: begin // Send Index '0'-'3'
                        if (!tx_busy && !tx_start) begin tx_data <= "0" + logged_btn_id; tx_start <= 1; btn_log_state <= 6; end
                    end
                    6: begin // Send '\n'
                        if (!tx_busy && !tx_start) begin tx_data <= 8'h0A; tx_start <= 1; btn_log_state <= 0; end
                    end
                endcase
            end else if (rx_ready) begin
                // UART REPL (Standard Titi Commands)
                if (rx_data == "T") begin
                    repl_leds <= 4'b1111; // DASH command
                end else if (rx_data == "I") begin
                    repl_leds <= 4'b0011; // DOT command
                end else if (rx_data == "R") begin
                    repl_leds <= 4'b0000; // Reset/OFF command
                end else begin
                    // Fallback: use lower nibble
                    repl_leds <= rx_data[3:0];
                end
                
                // Echo back
                tx_data <= rx_data;
                tx_start <= 1;
            end

            // Combine Morse display and REPL state
            // XOR makes the blink visible against a static REPL state
            led <= morse_leds ^ repl_leds;
        end
    end

endmodule
