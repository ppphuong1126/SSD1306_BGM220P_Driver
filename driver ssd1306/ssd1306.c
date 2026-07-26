#include "ssd1306.h"
#include "font5x7.h"
#include <stdint.h>


#include "sl_i2cspm_instances.h"
#include "sl_i2cspm_oled_config.h"
#include "em_i2c.h"


static void ssd1306_write_data(uint8_t data);

#define OLED_ADDR 0x3C
static uint8_t cursor_x = 0;
static uint8_t cursor_y = 0;
static void ssd1306_write_command(uint8_t cmd)
{
    uint8_t data[2];

    data[0] = 0x00;
    data[1] = cmd;

    I2C_TransferSeq_TypeDef seq;

    seq.addr = OLED_ADDR << 1;
    seq.flags = I2C_FLAG_WRITE;

    seq.buf[0].data = data;
    seq.buf[0].len = 2;

    I2CSPM_Transfer(
        SL_I2CSPM_OLED_PERIPHERAL,
        &seq
    );
}


void ssd1306_init(void)
{
    ssd1306_write_command(0xAE);
    ssd1306_write_command(0xD5);
    ssd1306_write_command(0x80);
    ssd1306_write_command(0xA8);
    ssd1306_write_command(0x3F);
    ssd1306_write_command(0xD3);
    ssd1306_write_command(0x00);
    ssd1306_write_command(0x40);

    ssd1306_write_command(0x8D);
    ssd1306_write_command(0x14);

    ssd1306_write_command(0x20);
    ssd1306_write_command(0x00);

    ssd1306_write_command(0xA1);
    ssd1306_write_command(0xC8);

    ssd1306_write_command(0xDA);
    ssd1306_write_command(0x12);

    ssd1306_write_command(0x81);
    ssd1306_write_command(0xCF);

    ssd1306_write_command(0xD9);
    ssd1306_write_command(0xF1);

    ssd1306_write_command(0xDB);
    ssd1306_write_command(0x40);

    ssd1306_write_command(0xA4);
    ssd1306_write_command(0xA6);

    ssd1306_write_command(0xAF);
}


void ssd1306_clear(void)
{
        for(uint8_t page = 0; page < 8; page++)
    {
        ssd1306_write_command(0xB0 + page);
        ssd1306_write_command(0x00);
        ssd1306_write_command(0x10);

        for(uint8_t col = 0; col < 128; col++)
        {
            ssd1306_write_data(0x00);
        }
    }

    cursor_x = 0;
    cursor_y = 0;
}


void ssd1306_set_cursor(uint8_t x, uint8_t y)
{
    cursor_x = x;
    cursor_y = y;    
    ssd1306_write_command(0xB0 + y);

    ssd1306_write_command(0x00 + (x & 0x0F));

    ssd1306_write_command(0x10 + ((x >> 4) & 0x0F));
}


void ssd1306_write_char(char c)
{
    const uint8_t *ch;

    switch(c)
    {
        case 'R': ch = font5x7[0]; break;
        case 'E': ch = font5x7[1]; break;
        case 'A': ch = font5x7[2]; break;
        case 'D': ch = font5x7[3]; break;
        case 'Y': ch = font5x7[4]; break;
        default: return;
    }

    for(int i=0;i<5;i++)
    {
        ssd1306_write_data(ch[i]);
    }

    ssd1306_write_data(0x00);

    cursor_x += 6;
    ssd1306_set_cursor(cursor_x,cursor_y);
}


void ssd1306_write_string(char *str)
{
        while(*str)
    {
        ssd1306_write_char(*str++);
    }
}

static void ssd1306_write_data(uint8_t data)
{
    uint8_t buf[2];

    buf[0] = 0x40;
    buf[1] = data;

    I2C_TransferSeq_TypeDef seq;

    seq.addr = OLED_ADDR << 1;
    seq.flags = I2C_FLAG_WRITE;

    seq.buf[0].data = buf;
    seq.buf[0].len = 2;

    I2CSPM_Transfer(
        SL_I2CSPM_OLED_PERIPHERAL,
        &seq
    );
}


