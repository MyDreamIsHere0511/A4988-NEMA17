/**
  ******************************************************************************
  * Ten Tep      : LCD1602_I2C.h
  ******************************************************************************
**/
#ifndef __LCD1602_I2C_H
#define __LCD1602_I2C_H

#include <stdint.h>

// I2C: 0x27 << 1 = 0x4E
#ifndef LCD_I2C_ADDR
#define LCD_I2C_ADDR 0x4E 
#endif

void LCD_Init(void);                      // Khoi tao LCD
void LCD_Gotoxy(uint8_t x, uint8_t y);    // Di chuyen con tro
void LCD_Clear(void);                     // Xoa man hinh
void LCD_PutChar(char Data);              // In 1 ky tu
void LCD_Puts(char *s);                   // In chuoi ky tu
void LCD_SendCommand(uint8_t command);    // Gui lenh dieu khien

void LCD_CursorLeft(void);
void LCD_CursorRight(void);
void LCD_ShiftLeft(void);
void LCD_ShiftRight(void);
void LCD_ScrollLeft(uint8_t steps, uint16_t ms);
void LCD_ScrollRight(uint8_t steps, uint16_t ms);

void LCD_Backlight(uint8_t state); // 1: Bat, 0: Tat

#endif
