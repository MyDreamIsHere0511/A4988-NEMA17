// clang-format off
/**
 ******************************************************************************
 * Ten Tep :        DEF_16F887.h
 * Tom Tat :        Khai bao, dinh nghia mot so thanh ghi cho PIC16F887
 ******************************************************************************
 */
#ifndef __DEF_16F887_H
#define __DEF_16F887_H
#byte PORTA = 0x05
#byte PORTB = 0x06
#byte PORTC = 0x07
#byte PORTD = 0x08
#byte PORTE = 0x09
// Thanh Ghi Huong
#byte DDRA = 0x85
#byte DDRB = 0x86
#byte DDRC = 0x87
#byte DDRD = 0x88
#byte DDRE = 0x89

/*********************IN/OUT**********************/
#define DDROUT 0
#define DDRIN 1
/*********************PORTA**********************/
#bit PORTA5 = PORTA.5
#define PINA5 PORTA5
#bit PORTA4 = PORTA.4
#define PINA4 PORTA4
#bit PORTA3 = PORTA.3
#define PINA3 PORTA3
#bit PORTA2 = PORTA.2
#define PINA2 PORTA2
#bit PORTA1 = PORTA.1
#define PINA1 PORTA1
#bit PORTA0 = PORTA.0
#define PINA0 PORTA0

#bit DDRA0 = DDRA.0
#bit DDRA1 = DDRA.1
#bit DDRA2 = DDRA.2
#bit DDRA3 = DDRA.3
#bit DDRA4 = DDRA.4
#bit DDRA5 = DDRA.5
/*********************PORTB**********************/
#bit PORTB7 = PORTB.7
#define PINB7 PORTB7
#bit PORTB6 = PORTB.6
#define PINB6 PORTB6
#bit PORTB5 = PORTB.5
#define PINB5 PORTB5
#bit PORTB4 = PORTB.4
#define PINB4 PORTB4
#bit PORTB3 = PORTB.3
#define PINB3 PORTB3
#bit PORTB2 = PORTB.2
#define PINB2 PORTB2
#bit PORTB1 = PORTB.1
#define PINB1 PORTB1
#bit PORTB0 = PORTB.0
#define PINB0 PORTB0

#bit DDRB0 = DDRB.0
#bit DDRB1 = DDRB.1
#bit DDRB2 = DDRB.2
#bit DDRB3 = DDRB.3
#bit DDRB4 = DDRB.4
#bit DDRB5 = DDRB.5
#bit DDRB6 = DDRB.6
#bit DDRB7 = DDRB.7
/*********************PORTC**********************/
#bit PORTC7 = PORTC.7
#define PINC7 PORTC7
#bit PORTC6 = PORTC.6
#define PINC6 PORTC6
#bit PORTC5 = PORTC.5
#define PINC5 PORTC5
#bit PORTC4 = PORTC.4
#define PINC4 PORTC4
#bit PORTC3 = PORTC.3
#define PINC3 PORTC3
#bit PORTC2 = PORTC.2
#define PINC2 PORTC2
#bit PORTC1 = PORTC.1
#define PINC1 PORTC1
#bit PORTC0 = PORTC.0
#define PINC0 PORTC0

#bit DDRC0 = DDRC.0
#bit DDRC1 = DDRC.1
#bit DDRC2 = DDRC.2
#bit DDRC3 = DDRC.3
#bit DDRC4 = DDRC.4
#bit DDRC5 = DDRC.5
#bit DDRC6 = DDRC.6
#bit DDRC7 = DDRC.7
/*********************PORTD**********************/
#bit PORTD7 = PORTD.7
#define PIND7 PORTD7
#bit PORTD6 = PORTD.6
#define PIND6 PORTD6
#bit PORTD5 = PORTD.5
#define PIND5 PORTD5
#bit PORTD4 = PORTD.4
#define PIND4 PORTD4
#bit PORTD3 = PORTD.3
#define PIND3 PORTD3
#bit PORTD2 = PORTD.2
#define PIND2 PORTD2
#bit PORTD1 = PORTD.1
#define PIND1 PORTD1
#bit PORTD0 = PORTD.0
#define PIND0 PORTD0

#bit DDRD0 = DDRD.0
#bit DDRD1 = DDRD.1
#bit DDRD2 = DDRD.2
#bit DDRD3 = DDRD.3
#bit DDRD4 = DDRD.4
#bit DDRD5 = DDRD.5
#bit DDRD6 = DDRD.6
#bit DDRD7 = DDRD.7
/*********************PORTE**********************/
#bit PORTE2 = PORTE.2
#define PINE2 PORTE2
#bit PORTE1 = PORTE.1
#define PINE1 PORTE1
#bit PORTE0 = PORTE.0
#define PINE0 PORTE0

#bit DDRE0 = DDRE.0
#bit DDRE1 = DDRE.1
#bit DDRE2 = DDRE.2
/*********************END**********************/
#endif
//-------------------END OF FILE -----------------------
//------------------------------------------------------
