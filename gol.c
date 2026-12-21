#include <stdint.h>
#include <stddef.h>

#define PICO_WRITE(x) (*((volatile uint8_t *)0xfa3001) = x)
#define PICO_DATA_WRITE(x) (*((volatile uint8_t *)0xfa3003) = x)

uint8_t buf_a[128][96];
uint8_t buf_b[128][96];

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
  uint8_t (*front)[128][96] = &buf_a;
  uint8_t (*back)[128][96] = &buf_b;

  PICO_WRITE(0x03); // bitmap mode
  PICO_WRITE(0x0e); // low res mode

  // timer data is at $0600
  while ((prng_state = *((volatile uint16_t *)0x000600)) == 0)
    ;

  for (int y = 0; y < 96; y++) {
    for (int x = 0; x < 128; x++) {
      (*front)[x][y] = ((rand16() >> 2) & 1) ? 0xff : 0x00;
    }
  }

  while (1) {
    for (uint8_t y = 0; y < 96; y++) {
      for (uint8_t x = 0; x < 128; x++) {
	uint8_t neighbors = 0;
	
	//left
	neighbors += ((*front)[(x - 1) % 128][y] == 0xff) ? 1 : 0;
	
	//right
	neighbors += ((*front)[(x + 1) % 128][y] == 0xff) ? 1 : 0;

	//top
	neighbors += ((*front)[x][(y - 1) % 96] == 0xff) ? 1 : 0;
	
	//bottom
	neighbors += ((*front)[x][(y + 1) % 96] == 0xff) ? 1 : 0;

	//topleft
	neighbors += ((*front)[(x - 1) % 128][(y - 1) % 96] == 0xff) ? 1 : 0;

	//topright
	neighbors += ((*front)[(x + 1) % 128][(y - 1) % 96] == 0xff) ? 1 : 0;

	//bottomleft
	neighbors += ((*front)[(x - 1) % 128][(y + 1) % 96] == 0xff) ? 1 : 0;

	//bottomright
	neighbors += ((*front)[(x + 1) % 128][(y + 1) % 96] == 0xff) ? 1 : 0;
	
	if ((*front)[x][y] == 0xff)
	  (*back)[x][y] = (neighbors == 2 || neighbors == 3) ? 0xff : 0x00;
	else
	  (*back)[x][y] = (neighbors == 3) ? 0xff : 0x00;

	PICO_DATA_WRITE((*front)[x][y]);
      }
    }
    uint8_t (*tmp)[128][96] = front;
    front = back;
    back = tmp;
  }
}
