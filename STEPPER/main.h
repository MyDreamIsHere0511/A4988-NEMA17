/**
  ******************************************************************************
  * Ten Tep      : main.h
  ******************************************************************************
**/
#ifndef __MAIN_H
#define __MAIN_H

#include <16F887.h>
#include <stdint.h> 

#device ADC=10 

#FUSES HS           // High Speed Crystal (>4MHz)
#FUSES NOWDT        // No Watch Dog Timer
#FUSES NOBROWNOUT   // No brownout reset
#FUSES NOLVP        // No low voltage programming
#FUSES NOPROTECT    // Code not protected

#use delay(crystal=20MHz)

// UART
#use rs232(baud=9600, parity=N, xmit=PIN_C6, rcv=PIN_C7, bits=8)

//(C3=SCL, C4=SDA)
#use i2c(Master, Fast=100000, sda=PIN_C4, scl=PIN_C3)

// Dinh nghia kieu du lieu 
typedef int1 bit;       
typedef float float32_t;

#include "libraries\LCD1602_I2C\LCD1602_I2C.h"


// --- PIN CONFIG ---
#define EN_PIN    PIN_D0
#define STEP_X    PIN_D1
#define DIR_X     PIN_D2
#define STEP_Y    PIN_D3
#define DIR_Y     PIN_D4

// --- BUTTON ---
#define btn_1     PIN_B4   
#define btn_2     PIN_B1   
#define btn_stop  PIN_B2   

#endif
