module crc16 (
    input logic clk, reset, clear, valid,
    input logic [7:0] data,
    output logic [15:0] crc
);
    logic [15:0] next_crc;
    always_comb begin
        next_crc = crc ^ {8'b0, data};
        for (int i = 0; i < 8; i++) begin
            if (next_crc[0]) next_crc = (next_crc >> 1) ^ 16'hA001;
            else next_crc = next_crc >> 1;
        end
    end
    always_ff @(posedge clk) begin
        if (reset || clear) crc <= 16'hFFFF;
        else if (valid) crc <= next_crc;
    end
endmodule
