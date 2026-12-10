`timescale 1ns/1ps
module tb_crc16;
    logic clk=0, reset=1, clear=0, valid=0;
    logic [7:0] data=0;
    wire [15:0] crc;
    crc16 dut(.*);
    always #5 clk=~clk;
    task send(input logic [7:0] b);
        @(negedge clk); data=b; valid=1;
        @(negedge clk); valid=0;
    endtask
    initial begin
        $dumpfile("build/crc16.vcd"); $dumpvars(0,tb_crc16);
        @(negedge clk); reset=0;
        for (integer i=49;i<=57;i=i+1) send(i[7:0]);
        if (crc !== 16'h4B37) $fatal(1,"CRC mismatch: %h",crc);
        @(negedge clk); clear=1;
        @(negedge clk); clear=0;
        if (crc !== 16'hFFFF) $fatal(1,"Clear failed");
        send(8'h00);
        if (crc !== 16'h40BF) $fatal(1,"Binary CRC mismatch");
        $display("PASS: CRC16 known vector, clear, and binary input"); $finish;
    end
endmodule
