/**
  ******************************************************************************
  * Ten Tep      : LCD1602_I2C.c
  * Tom Tat      : Driver dieu khien LCD qua I2C (PCF8574)
  ******************************************************************************
**/

#include "..\..\main.h"
#include "LCD1602_I2C.h"

// Cac bit dieu khien tren PCF8574
#define LCD_BACKLIGHT_BIT 0x08  
#define LCD_ENABLE_BIT    0x04  
#define LCD_RW_BIT        0x02  
#define LCD_RS_BIT        0x01  

uint8_t _backlight_val = LCD_BACKLIGHT_BIT;

// Gui 1 byte du lieu xuong IC PCF8574
void LCD_I2C_Expander_Write(uint8_t data) {
    i2c_start();
    i2c_write(LCD_I2C_ADDR);
    i2c_write(data | _backlight_val);
    i2c_stop();
}

// Tao xung Enable de chot du lieu
void LCD_I2C_Pulse_Enable(uint8_t data) {
    LCD_I2C_Expander_Write(data | LCD_ENABLE_BIT);
    delay_us(5);
    LCD_I2C_Expander_Write(data & ~LCD_ENABLE_BIT);
    delay_us(50);
}

// Gui 4 bit (Nibble) du lieu xuong LCD
void LCD_I2C_Send_4Bit(uint8_t nibble, uint8_t mode) {
    uint8_t data_packet = (nibble & 0xF0);
    
    if (mode) {
        data_packet |= LCD_RS_BIT;
    }
    LCD_I2C_Pulse_Enable(data_packet);
}

// Gui 1 Byte day du (chia lam 2 lan gui 4 bit)
void LCD_I2C_Send_Byte(uint8_t value, uint8_t mode) {
    uint8_t high_nibble = value & 0xF0;
    uint8_t low_nibble  = (value << 4) & 0xF0;
    
    LCD_I2C_Send_4Bit(high_nibble, mode);
    LCD_I2C_Send_4Bit(low_nibble, mode);
}

// --- USER INTERFACE FUNCTIONS ---

// Gui lenh dieu khien (RS=0)
void LCD_SendCommand(uint8_t command) {
    LCD_I2C_Send_Byte(command, 0);
}

// Gui ky tu hien thi (RS=1)
void LCD_PutChar(char Data) {
    LCD_I2C_Send_Byte(Data, 1);
}

// Khoi tao LCD che do 4-bit
void LCD_Init(void) {
    delay_ms(50); 
    
    // Reset sequence
    LCD_I2C_Send_4Bit(0x30, 0); delay_ms(5);
    LCD_I2C_Send_4Bit(0x30, 0); delay_ms(5);
    LCD_I2C_Send_4Bit(0x30, 0); delay_us(150);
    
    LCD_I2C_Send_4Bit(0x20, 0); // 4-bit mode
    
    // Cau hinh mac dinh
    LCD_SendCommand(0x28); // 2 lines, 5x8 matrix
    LCD_SendCommand(0x0C); // Display on, cursor off
    LCD_SendCommand(0x06); // Increment cursor
    LCD_Clear();
}

// Di chuyen con tro den vi tri (x,y)
void LCD_Gotoxy(uint8_t x, uint8_t y) {
    uint8_t address;
    if(!y) address = (0x80 + x);
    else   address = (0xC0 + x);
    LCD_SendCommand(address);
}

// Xoa man hinh
void LCD_Clear(void) {
    LCD_SendCommand(0x01);
    delay_ms(2);
}

// In chuoi ky tu (Chi dung cho chuoi RAM)
void LCD_Puts(char *s) {
    while (*s) {
        LCD_PutChar(*s);
        s++;
    }
}

// Dich con tro sang trai
void LCD_CursorLeft(void) {
    LCD_SendCommand(0x10);
}

// Dich con tro sang phai
void LCD_CursorRight(void) {
    LCD_SendCommand(0x14);
}

// Dich man hinh sang trai
void LCD_ShiftLeft(void) {
    LCD_SendCommand(0x18);
}

// Dich man hinh sang phai
void LCD_ShiftRight(void) {
    LCD_SendCommand(0x1C);
}

// Cuon man hinh sang trai n buoc
void LCD_ScrollLeft(uint8_t steps, uint16_t ms) {
    uint8_t i;
    for(i = 0; i < steps; i++) {
        LCD_ShiftLeft();
        delay_ms(ms);
    }
}

// Cuon man hinh sang phai n buoc
void LCD_ScrollRight(uint8_t steps, uint16_t ms) {
    uint8_t i;
    for(i = 0; i < steps; i++) {
        LCD_ShiftRight();
        delay_ms(ms);
    }
}

// Bat/Tat den nen
void LCD_Backlight(uint8_t state) {
    _backlight_val = state ? LCD_BACKLIGHT_BIT : 0;
    LCD_I2C_Expander_Write(0);
}
