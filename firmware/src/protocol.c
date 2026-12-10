#include "protocol.h"
uint16_t crc16(const uint8_t *data, unsigned n)
{
    uint16_t crc = 0xffff;
    while (n--) {
        crc ^= *data++;
        for (unsigned i = 0; i < 8; i++)
            crc = (crc >> 1) ^ ((crc & 1) ? 0xa001 : 0);
    }
    return crc;
}
int16_t read16(const uint8_t *p) { return (int16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8)); }
void write16(uint8_t *p, int16_t v) { p[0] = (uint8_t)v; p[1] = (uint16_t)v >> 8; }
void makeFrame(uint8_t *f, uint8_t type, uint8_t seq, const int16_t *v)
{
    f[0] = 0xaa; f[1] = 0x55; f[2] = type; f[3] = seq;
    for (unsigned i = 0; i < 4; i++) write16(f + 4 + 2*i, v[i]);
    write16(f + 12, (int16_t)crc16(f + 2, 10));
}
int parseByte(uint8_t byte, uint8_t *out)
{
    static uint8_t buf[FRAME_SIZE];
    static unsigned n;
    if (!n && byte != 0xaa) return 0;
    if (n == 1 && byte != 0x55) { n = (byte == 0xaa); return 0; }
    buf[n++] = byte;
    if (n < FRAME_SIZE) return 0;
    if (crc16(buf + 2, 10) == (uint16_t)read16(buf + 12)) {
        for (unsigned i = 0; i < FRAME_SIZE; i++) out[i] = buf[i];
        n = 0; return 1;
    }
    // Retain a possible next frame prefix after a damaged packet.
    unsigned start = 1;
    while (start < n && !(buf[start] == 0xaa &&
           (start + 1 == n || buf[start + 1] == 0x55))) start++;
    n -= start;
    for (unsigned i = 0; i < n; i++) buf[i] = buf[start + i];
    return 0;
}
