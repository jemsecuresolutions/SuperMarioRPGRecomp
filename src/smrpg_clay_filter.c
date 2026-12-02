#include "smrpg_clay_filter.h"
#include <stddef.h>
#include <string.h>

static unsigned distance(const uint8_t *a, const uint8_t *b) {
  int db = (int)a[0] - b[0], dg = (int)a[1] - b[1], dr = (int)a[2] - b[2];
  return (unsigned)((db < 0 ? -db : db) + (dg < 0 ? -dg : dg) * 2 +
                    (dr < 0 ? -dr : dr));
}
static void mix(uint8_t *dst, const uint8_t *a, const uint8_t *b, unsigned w) {
  for (int c = 0; c < 3; ++c)
    dst[c] = (uint8_t)((a[c] * (256u-w) + b[c] * w + 128u) >> 8);
  dst[3] = 255;
}
/* Reconstruct a rounded diagonal only when adjacent neighbors agree and
 * opposite neighbors differ. Low-contrast smoothing never crosses a strong
 * edge. No history or game-state access: deterministic at every frame. */
static void corner(uint8_t *dst, const uint8_t *center, const uint8_t *a,
                   const uint8_t *b, const uint8_t *opp_a,
                   const uint8_t *opp_b, unsigned weight) {
  if (distance(a,b) <= 32 && distance(a,opp_a) > 48 &&
      distance(b,opp_b) > 48 && distance(center,a) > 12) {
    uint8_t avg[4];
    mix(avg,a,b,128);
    mix(dst,center,avg,weight);
  }
}
void smrpg_clay_filter(const uint8_t *src, int width, int height,
                       uint8_t *dst, int strength) {
  if (!src || !dst || width <= 0 || height <= 0 ||
      width > 1024 || height > 224) return;
  if (strength < 0) strength = 0;
  if (strength > 100) strength = 100;
  const unsigned weight = (unsigned)strength * 192u / 100u;
  const size_t stride = (size_t)width * 4u;
  const size_t out_stride = stride * SMRPG_CLAY_SCALE;
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      const uint8_t *p = src + (size_t)y * stride + (size_t)x * 4u;
      const uint8_t *n = y ? p - stride : p;
      const uint8_t *s = y+1 < height ? p + stride : p;
      const uint8_t *w = x ? p - 4 : p;
      const uint8_t *e = x+1 < width ? p + 4 : p;
      uint8_t center[4] = {p[0],p[1],p[2],255};
      const uint8_t *neighbors[4] = {n,s,w,e};
      /* Soften small quantization steps without erasing dark outlines. */
      unsigned sums[3] = {p[0]*4u,p[1]*4u,p[2]*4u}, count = 4;
      for (int i=0;i<4;++i) {
        if (distance(p,neighbors[i]) <= 40) {
          for (int c=0;c<3;++c) sums[c] += neighbors[i][c];
          ++count;
        }
      }
      uint8_t average[4] = {(uint8_t)(sums[0]/count),
                            (uint8_t)(sums[1]/count),
                            (uint8_t)(sums[2]/count),255};
      mix(center,p,average,(unsigned)strength*160u/100u);
      uint8_t *top = dst + (size_t)y * 3u * out_stride + (size_t)x * 12u;
      uint8_t *mid = top + out_stride, *bot = mid + out_stride;
      for (int i=0;i<3;++i) {
        memcpy(top+i*4,center,4); memcpy(mid+i*4,center,4);
        memcpy(bot+i*4,center,4);
      }
      if (strength) {
        corner(top,center,n,w,s,e,weight);
        corner(top+8,center,n,e,s,w,weight);
        corner(bot,center,s,w,n,e,weight);
        corner(bot+8,center,s,e,n,w,weight);
      }
    }
  }
}
