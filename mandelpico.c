/*
  translated from my 65816 code which is in turn translated
  from ken shirriff's bcpl code for the xerox alto
*/

#include <stdint.h>
#include <stddef.h>

void moire(uint8_t);

const uint8_t colors[21] = {
  63, 62, 61, 60, 59, 58, 57, 57, 56, 56, 40, 40, 41, 41, 42, 43, 44, 45, 46, 47, 0
};

int main() {
  const int16_t x0 = 0xe000;
  const int16_t x1 = 0x1000;
  const int16_t y0 = 0xf000;
  const int16_t y1 = 0x1000;
  const int16_t xstep = 0x0013;
  const int16_t ystep = 0x0011;

  int16_t cx, cy, xv, yv, x2, y2, xy;

  *((volatile uint8_t *)0xfa3001) = 0x03;

  cy = y0;

  for (int i = 480; i > 0; i--) {
    cx = x0;
    for (int j = 640; j > 0; j--) {
      xv = cx;
      yv = cy;
      int n;
      for (n = 0; n < 20; n++) {
	y2 = (yv * yv) >> 12;
	x2 = (xv * xv) >> 12;
	if (x2 + y2 <= 0x4000) {
	  xy = (xv * yv) >> 12;
	  yv = xy + xy + cy;
	  xv = (x2 - y2) + cx;
	} else {
	  break;
	}
      }
      *((volatile uint8_t *)0xfa3003) = colors[n];
      cx += xstep;
    }
    cy += ystep;
  }
  *((volatile uint8_t *)0xfa3001) = 0x01;
}
