/**
 * Hunter Adams (vha3@cornell.edu)
 * modifed for 16 colors by BRL4
 * modified for 256 colors by cookie99999
 *
 * HARDWARE CONNECTIONS
 *  - GPIO 11 - hsync
 *  - GPIO 12 - vsync
 *  - GPIO 13-20 - V, B1, B2, G0, G1, G2, R1, R2
 *  - V is the shared LSB of B and R
 *  - Bit 0 -> 720 ohm resistor -> VGA color pin
 *  - Bit 1 -> 470 ohm resistor -> VGA color pin
 *  - Bit 2 -> 330 ohm resistor -> VGA color pin
 *
 * RESOURCES USED
 *  - PIO state machines 0, 1, and 2 on PIO instance 0
 *  - DMA channels 0, 1, 2, and 3
 *  - 153.6 kBytes of RAM (for pixel color data)
 *
 * NOTE
 *  - This is a translation of the display primitives
 *    for the PIC32 written by Bruce Land and students
 *
 */
// Give the I/O pins that we're using some names that make sense - usable in main()
enum vga_pins { HSYNC=11, VSYNC, V, B1, B2, G0, G1, G2, R1, R2} ;

// We can only produce 16 (4-bit) colors, so let's give them readable names - usable in main()
enum colors { BLACK, DK_GREEN, GREEN, LT_GREEN,
            DK_BLUE, BLUE, LT_BLUE, CYAN,
            RED, DK_ORANGE, ORANGE, YELLOW, 
            MAGENTA, PINK, LT_PINK, WHITE} ;

// VGA primitives - usable in main
void init_VGA(void) ;
void draw_pixel(short x, short y, uint8_t color);
void draw_v_line(short x, short y, short h, uint8_t color);
void draw_h_line(short x, short y, short w, uint8_t color);
void draw_line(short x0, short y0, short x1, short y1, uint8_t color);
void draw_tri(short x1, short y1, short x2, short y2, short x3, short y3, uint8_t color);
void draw_rect(short x, short y, short w, short h, uint8_t color);
void fill_rect(short x, short y, short w, short h, uint8_t color);
void draw_char(short x, short y, uint8_t c, uint8_t color, uint8_t bg, unsigned char size);
void set_cursor(short x, short y);
void setTextColor(uint8_t c);
void set_text_color(uint8_t c, uint8_t bg);
void set_text_size(unsigned char s);
void set_text_wrap(char w);
void draw_char_cursor(uint8_t c);
void write_string(char* str);
