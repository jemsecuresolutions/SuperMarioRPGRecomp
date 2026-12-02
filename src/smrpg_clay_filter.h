#ifndef SMRPG_CLAY_FILTER_H
#define SMRPG_CLAY_FILTER_H
#include <stdint.h>
enum { SMRPG_CLAY_SCALE = 3 };
/* Input/output are tightly packed, little-endian ARGB8888 (B,G,R,X).
 * Buffers must be distinct. Output is 3*width by 3*height. */
void smrpg_clay_filter(const uint8_t *src, int width, int height,
                       uint8_t *dst, int strength);
#endif
