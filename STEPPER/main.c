#include "main.h" 
#include "libraries\LCD1602_I2C\LCD1602_I2C.c" 

// --- CONFIG ---
#define stop      0
#define accel     1
#define run       2
#define decel     3

#define div_accel    15  // Khoi dong em
#define div_decel    5   // Dung nhanh

// --- SPEED TABLE (100 STEPS) ---
const unsigned int16 SPEED_TABLE[100] = {
   50536, 50672, 50809, 50945, 51081, 51218, 51354, 51490, 51627, 51763,
   51900, 52036, 52172, 52309, 52445, 52581, 52718, 52854, 52990, 53127,
   53263, 53400, 53536, 53672, 53809, 53945, 54081, 54218, 54354, 54490,
   54627, 54763, 54900, 55036, 55172, 55309, 55445, 55581, 55718, 55854,
   55990, 56127, 56263, 56400, 56536, 56672, 56809, 56945, 57081, 57218,
   57354, 57490, 57627, 57763, 57900, 58036, 58172, 58309, 58445, 58581,
   58718, 58854, 58990, 59127, 59263, 59400, 59536, 59672, 59809, 59945,
   60081, 60218, 60354, 60490, 60627, 60763, 60900, 61036, 61172, 61309,
   61445, 61581, 61718, 61854, 61990, 62127, 62263, 62400, 62536, 62672,
   62809, 62945, 63081, 63218, 63354, 63490, 63627, 63763, 63900, 64036
};

// --- GLOBALS ---
unsigned int8 table_index = 0; 
unsigned int8 div_step = 0;      
int8 motor_state = stop;         
int1 dir_motor = 1;              
int1 reverse = 0;                
int1 lcd_flag = 0;               

// --- FUNCTIONS ---
void set_direction(int1 dir) {
   if (dir == 1) { 
      output_high(DIR_X); output_low(DIR_Y);
   } else {        
      output_low(DIR_X); output_high(DIR_Y);
   }
}

void show_startup_screen() {
   LCD_Clear();
   LCD_Gotoxy(0, 0); printf(LCD_PutChar, "  A4988 NEMA17 ");
   LCD_Gotoxy(0, 1); printf(LCD_PutChar, "    PIC16F887  ");
}

void show_running_screen(int1 dir) {
   LCD_Clear();
   LCD_Gotoxy(0, 0);
   if (dir == 1) printf(LCD_PutChar, " DANG CHAY TIEN ");
   else          printf(LCD_PutChar, " DANG CHAY LUI  ");
   
   LCD_Gotoxy(0, 1); printf(LCD_PutChar, "Speed.....");
}

// --- INTERRUPT ---
#INT_TIMER1
void TIMER1_isr(void) {
   set_timer1(SPEED_TABLE[table_index]);
   
   output_high(STEP_X); output_high(STEP_Y);
   delay_us(2);
   output_low(STEP_X); output_low(STEP_Y);
   
   if (motor_state == accel) {
      div_step++;
      if (div_step >= div_accel) { 
         div_step = 0;
         if (table_index < 99) table_index++; 
         else motor_state = run; 
      }
   }
   else if (motor_state == decel) {
      div_step++;
      if (div_step >= div_decel) { 
         div_step = 0;
         if (table_index > 0) {
            table_index--; 
         } else {
            if (reverse == 1) {
               reverse = 0;               
               dir_motor = !dir_motor;    
               set_direction(dir_motor);  
               motor_state = accel;
               lcd_flag = 1;         
            } else {
               motor_state = stop;
               disable_interrupts(INT_TIMER1);
            }
         }
      }
   }
}

// --- MAIN ---
void main() {
   setup_adc_ports(NO_ANALOGS); 
   set_tris_b(0xFF); 
   set_tris_d(0x00); 
   port_b_pullups(TRUE); 
   
   LCD_Init();
   show_startup_screen(); 
   
   setup_timer_1(T1_INTERNAL | T1_DIV_BY_1);
   disable_interrupts(INT_TIMER1);
   enable_interrupts(GLOBAL); 

   output_high(EN_PIN); 
   
   delay_ms(100); 
   printf("\r\n=== A4988 PIC16f887 ===\r\n");

   while(TRUE) {
      // LCD Update
      if (lcd_flag == 1) {
         lcd_flag = 0;
         LCD_Clear();
         LCD_Gotoxy(0, 0); printf(LCD_PutChar, " DANG DAO CHIEU "); 
         LCD_Gotoxy(0, 1); printf(LCD_PutChar, "     WAITING    ");
         delay_ms(500); 
         show_running_screen(dir_motor);
         printf("Direction : %d\r\n", dir_motor);
      }

      // Stop Button
      if(input(btn_stop) == 0) {
         if (motor_state != stop) printf("STOP MOTOR !\r\n");
         disable_interrupts(INT_TIMER1); 
         output_high(EN_PIN);            
         motor_state = stop;
         reverse = 0;
         show_startup_screen();
         while(input(btn_stop) == 0); 
      }
      
      // Control Button
      if(input(btn_1) == 0) {
         delay_ms(20); 
         if(input(btn_1) == 0) {
            if (motor_state == stop) {
               printf(" Dir: %d\r\n", dir_motor);
               show_running_screen(dir_motor);
               
               table_index = 0; div_step = 0; reverse = 0;
               set_direction(dir_motor);
               output_low(EN_PIN);
               motor_state = accel; 
               
               clear_interrupt(INT_TIMER1);
               enable_interrupts(INT_TIMER1);
            }
            else if (motor_state == accel || motor_state == run) {
               printf("DANG DAO CHIEU...\r\n");
               LCD_Clear();
               LCD_Gotoxy(0, 0); printf(LCD_PutChar, " GIAM TOC DO... ");
               
               reverse = 1;       
               div_step = 0;      
               motor_state = decel;       
            }
            while(input(btn_1) == 0);
         }
      }
   }
}
