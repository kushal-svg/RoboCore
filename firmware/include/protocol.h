#ifndef PROTOCOL_H
#define PROTOCOL_H
#include <stdint.h>
#define FRAME_SIZE 14
#define CMD_STEP 1
#define CMD_STOP 2
#define CMD_STATUS 3
#define CMD_ARM 4
#define CMD_TIMING 5
#define RESP_STATUS 0x81
uint16_t crc16(const uint8_t *data, unsigned n);
int16_t read16(const uint8_t *p);
void write16(uint8_t *p, int16_t v);
int parseByte(uint8_t byte, uint8_t *frame);
void makeFrame(uint8_t *frame, uint8_t type, uint8_t seq, const int16_t *values);
#endif
