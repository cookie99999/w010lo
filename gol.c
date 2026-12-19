#include <stdint.h>
#include <stddef.h>

uint8_t buf_a[128*96];
uint8_t buf_b[128*96];

uint16_t prng_state;

uint16_t rand16() {
  uint16_t tmp = prng_state >> 7;
  prng_state ^= tmp;
  tmp = prng_state;
  tmp <<= 9;
  prng_state ^= tmp;
  tmp = prng_state;
  tmp >>= 13;
  prng_state ^= tmp;
  tmp = prng_state;
  return prng_state;
}

void putch(char c) {
  asm volatile ("1: btst.b #2, 0xfa1013\n"
		"beq 1b\n"
		"move.b %0, 0xfa1017"
		:
		:"r"(c)
		:"%d0");
}

void putstr(const char * s) {
  while (*s != '\0') {
    putch(*s);
    s++;
  }
}

void prbyte(unsigned char b) {
  unsigned char hi = (b >> 4) & 0x0f;
  hi += 0x30;
  if (hi > '9')
    hi += 7;
  putch(hi);
  b = (b & 0x0f) + 0x30;
  if (b > '9')
    b += 7;
  putch(b);
}

void prlong(unsigned int l) {
  prbyte((unsigned char)(l >> 24));
  prbyte((unsigned char)(l >> 16));
  prbyte((unsigned char)(l >> 8));
  prbyte((unsigned char)(l & 0xff));
}

int main() {
  uint8_t *front = &buf_a[0];
  uint8_t *back = &buf_b[0];

  *((volatile uint8_t *)0xfa3001) = 0x03;
  *((volatile uint8_t *)0xfa3001) = 0x0e;

  while ((prng_state = *((volatile uint16_t *)0x000600)) == 0)
    ;

  for (int i = 0; i < 128 * 96; i++) {
    front[i] = ((rand16() >> 2) & 1) ? 0x8f : 0x80;
  }

  while (1) {
    for (int i = 0; i < 128 * 96; i++) {
      uint8_t neighbors = 0;
      
      if (i % 128 == 0) // left edge, wrap
	neighbors += (front[i + 127] == 0x8f) ? 1 : 0;
      else
	neighbors += (front[i - 1] == 0x8f) ? 1 : 0;

      if (i % 128 == 127) // right edge, wrap
	neighbors += (front[i - 127] == 0x8f) ? 1 : 0;
      else
	neighbors += (front[i + 1] == 0x8f) ? 1 : 0;

      if (i < 128) // top edge, wrap
	neighbors += (front[i + ((128*96) - (128 - i))] == 0x8f) ? 1 : 0;
      else
	neighbors += (front[i - 96] == 0x8f) ? 1 : 0;

      if (i > 128 * 95) // bottom edge, wrap
	neighbors += (front[0 + (i % 128)] == 0x8f) ? 1 : 0;
      else
	neighbors += (front[i + 96] == 0x8f) ? 1 : 0;

      if (front[i] == 0x8f)
	back[i] = (neighbors == 2 || neighbors == 3) ? 0x8f : 0x80;
      else
	back[i] = (neighbors == 3) ? 0x8f : 0x80;

      *((volatile uint8_t *)0xfa3001) = front[i];
    }
    uint8_t *tmp = front;
    front = back;
    back = tmp;
  }
}
