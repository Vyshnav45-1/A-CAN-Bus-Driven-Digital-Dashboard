/*
 * File:   ECU1_main.c
 * Author: vyshn
 *
 * Created on 6 April, 2026, 10:09 PM
 */


#include <xc.h>
#include "ADC_header.h"
#include "clcd.h"
#include "matrix_keypad.h"
#include "can.h"
#include "msg_id.h"
#define _XTAL_FREQ 20000000UL


void main(void) 
{
    
    init_adc();
    //init_clcd();
    init_matrix_keypad();
    init_can();
    char Gear[9][3] = {"ON","GN","G1","G2","G3","G4","G5","GR","C_"};
    int index=0;
    unsigned char key;
    
    //clcd_print(Gear[0], LINE2(7));
    char data[4];
    char data1[4];
    uint16_t msg_id;
    uint8_t len;
   
    
    while(1)
    {
        int speed = read_adc(CHANNEL4)/10.33;
        char str[3];
        str[0] = (speed/10)+48;
        str[1] = (speed%10)+48;
        str[2] = '\0';
        can_transmit(SPEED_MSG_ID, str, 2);
        __delay_us(80);
        //can_receive(&msg_id, data, &len);
        //data[3] = '\0';
//        if (msg_id == SPEED_MSG_ID)
//        {
//           clcd_print("SPEED:", LINE1(0));
//           clcd_putch(data[0], LINE2(1));
//           clcd_putch(data[1], LINE2(2)); 
//        }
        
        
        key = read_switches(STATE_CHANGE);
        
        if (key == 1)
        {
            if (index < 7)
            {
                index++; 
                
            }
            
        }
        else if(key == 2)
        {
            if (index>1)
            {
                index--; 
                
            }
            
        }
        else if (key ==3)
        {
            index=8;
        }
        can_transmit(GEAR_MSG_ID, Gear[index], 2);
        __delay_us(80);
//        can_receive(&msg_id, data1, &len);
//        //data[3] = '\0';
//        if (msg_id == GEAR_MSG_ID)
//        {
//            clcd_print("GEAR:", LINE1(8));
//            clcd_putch(data1[0], LINE2(8));
//            clcd_putch(data1[1], LINE2(9));
//        }
        
    }
    
    
    return;
}
