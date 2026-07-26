#ifndef SSD1306_H
#define SSD1306_H

#include <stdint.h>

void ssd1306_init(void);
void ssd1306_clear(void);
void ssd1306_set_cursor(uint8_t x, uint8_t y);
void ssd1306_write_char(char c);
void ssd1306_write_string(char *str);
void ssd1306_test(void);
void ssd1306_fill_test(void);
#endif